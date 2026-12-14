
#include "indexing/TagsManager.h"

#include "helpers.h"
#include "languages/LanguageIndexer.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <utility>

#include <uv.h>

// Static member definitions.

std::mutex TagsManager::projectFolderMutex = {};
std::string TagsManager::projectFolder = "";

std::unordered_map<std::string, std::string> TagsManager::fileHashMap = {};

Tags TagsManager::tags = {};

std::thread TagsManager::indexingThread = {};
bool TagsManager::indexingRunning = false;

bool TagsManager::init() {
    try {
        indexingThread = std::thread([]() -> void {
            TagsManager::indexingWorker();
        });
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
    };
};

bool TagsManager::watchProject(
    const std::string& projectFolderP
) {
    {
        std::lock_guard<std::mutex> lock(projectFolderMutex);
        projectFolder = projectFolderP;
    }
};

void TagsManager::stopWatching() {
    {
        std::lock_guard<std::mutex> lock(projectFolderMutex);
        projectFolder = "";
    }
};

void TagsManager::indexingWorker() {
    while (true) {
        
    };
};


// -----------------------------------------------------------------------------
// File extension filtering
// -----------------------------------------------------------------------------

bool TagsManager::isSupportedFile(
    const std::string& filePath
) {
    return true;
};

void TagsManager::indexingWorker() {

    while (true) {

        IndexingTask task;

        {
            std::unique_lock<std::mutex> lock(queueMutex);

            queueCondition.wait(
                lock,
                []() {
                    return !indexingQueue.empty() || !indexingRunning;
                }
            );

            if (!indexingRunning && indexingQueue.empty()) {
                return;
            };

            task = std::move(indexingQueue.front());
            indexingQueue.pop();

            pendingFiles.erase(task.filePath);
        };

        if (task.type == TaskType::UPDATE) {
            updateFileTags(task.filePath);
        } else {
            removeFileTags(task.filePath);
        };

    }

}

void TagsManager::scanDirectory(
    const std::string& directory
) {

    std::queue<std::string> directories;

    directories.push(directory);

    while (!directories.empty()) {

        const std::string currentDirectory = directories.front();
        directories.pop();

        uv_fs_t request = {};

        int result = uv_fs_scandir(
            nullptr,
            &request,
            currentDirectory.c_str(),
            0,
            nullptr
        );

        if (result < 0) {

            std::cerr << "Failed to scan directory: " << currentDirectory << ": " << uv_strerror(result) << std::endl;

            uv_fs_req_cleanup(&request);

            continue;
        }

        uv_dirent_t entry;

        while (true) {

            result = uv_fs_scandir_next(&request, &entry);

            if (result == UV_EOF) {
                break;
            };

            if (result < 0) {
                std::cerr << "Directory scan error: " << uv_strerror(result) << std::endl;
                break;
            };

            const std::string name = entry.name;

            // Ignore special entries and common generated directories.

            if (name == "." || name == "..") {
                continue;
            };

            if (entry.type == UV_DIRENT_DIR) {

                if (
                    name == ".git" ||
                    name == "build" ||
                    name == "external"
                ) {
                    continue;
                };

                directories.push(currentDirectory + "/" + name);

            } else if (entry.type == UV_DIRENT_FILE) {
                const std::string filePath = currentDirectory + "/" + name;
                queueFile(filePath);
            };

        };

        uv_fs_req_cleanup(&request);

    };

};

bool TagsManager::registerProjectFolderWatcher(
    const std::string& folder
) {

    if (loopThread.joinable() || indexingThread.joinable()) {
        return false;
    };

    projectFolder = folder;

    // Initialise the libuv event loop.

    if (!loopInitialized) {

        int result = uv_loop_init(&loop);

        if (result != 0) {

            std::cerr << "Failed to initialise event loop: "
                      << uv_strerror(result) << '\n';

            return false;
        }

        loopInitialized = true;
    }

    // Initialise the directory watcher.

    int result = uv_fs_event_init(&loop, &folderWatcher);

    if (result != 0) {

        std::cerr << "Failed to initialise folder watcher: " << uv_strerror(result) << std::endl;

        uv_loop_close(&loop);
        loopInitialized = false;

        return false;
    }

    // Initialise the shutdown handle.

    result = uv_async_init(&loop, &shutdownHandle, onShutdown);

    if (result != 0) {

        std::cerr << "Failed to initialise shutdown handle: "
                  << uv_strerror(result) << '\n';

        uv_close(
            reinterpret_cast<uv_handle_t*>(&folderWatcher),
            nullptr
        );

        uv_run(&loop, UV_RUN_DEFAULT);

        uv_loop_close(&loop);
        loopInitialized = false;

        return false;
    }

    shutdownInitialized = true;

    // Start watching the project directory.

    result = uv_fs_event_start(
        &folderWatcher,
        onFolderChanged,
        projectFolder.c_str(),
        0
    );

    if (result != 0) {

        std::cerr << "Failed to start folder watcher: "
                  << uv_strerror(result) << '\n';

        uv_close(
            reinterpret_cast<uv_handle_t*>(&folderWatcher),
            nullptr
        );

        uv_close(
            reinterpret_cast<uv_handle_t*>(&shutdownHandle),
            nullptr
        );

        uv_run(&loop, UV_RUN_DEFAULT);

        uv_loop_close(&loop);

        loopInitialized = false;
        shutdownInitialized = false;

        return false;
    }

    watcherInitialized = true;

    // Start the indexing worker.

    {
        std::lock_guard<std::mutex> lock(queueMutex);

        indexingRunning = true;
    }

    indexingThread = std::thread(indexingWorker);

    // Start the event loop.

    loopThread = std::thread([]() {
        uv_run(&loop, UV_RUN_DEFAULT);
    });

    // Perform the initial project scan.
    // The watcher is already running, so changes during scanning
    // can also be queued.

    scanProjectFolder();

    return true;

}


// -----------------------------------------------------------------------------
// Stop project watcher and indexing worker
// -----------------------------------------------------------------------------

void TagsManager::stopProjectFolderWatcher() {

    // Stop the filesystem event loop.

    if (loopThread.joinable()) {

        if (shutdownInitialized) {
            uv_async_send(&shutdownHandle);
        }

        loopThread.join();
    }

    // Stop the indexing worker after the event loop has stopped
    // queueing new tasks. The worker drains any remaining tasks.

    if (indexingThread.joinable()) {

        {
            std::lock_guard<std::mutex> lock(queueMutex);

            indexingRunning = false;
        }

        queueCondition.notify_all();

        indexingThread.join();
    }

    // Close the event loop after all handles have closed.

    if (loopInitialized) {

        int result = uv_loop_close(&loop);

        if (result == 0) {

            loopInitialized = false;
            watcherInitialized = false;
            shutdownInitialized = false;

        } else {

            std::cerr << "Failed to close event loop: "
                      << uv_strerror(result) << '\n';
        }
    }

}

std::string TagsManager::tagsToString() {
    std::string resultString = "";
    {
        std::lock_guard<std::mutex> lock(tagsMutex);
        resultString = tags.toString();
    }
    return resultString;
};
