
#include "indexing/TagsManager.h"

#include "helpers.h"
#include "languages/LanguageIndexer.h"

#include <iostream>
#include <exception>
#include <queue>
#include <algorithm>
#include <chrono>
#include <unordered_set>

#include <uv.h>

// Static member definitions.

std::mutex TagsManager::projectFolderMutex = {};
std::string TagsManager::projectFolder = "";

std::unordered_map<std::string, FileMetadata> TagsManager::fileMetadataHashMap = {};

std::mutex TagsManager::tagsMutex = {};
Tags TagsManager::tags = {};

std::mutex TagsManager::excludedDirectorySetMutex = {};
std::unordered_set<std::string> TagsManager::excludedDirectorySet = {};

std::thread TagsManager::indexingThread = {};
bool TagsManager::indexingRunning = false;

std::atomic<bool> TagsManager::askingIndexingThreadToStop(false);

bool TagsManager::init() {
    try {
        if (indexingThread.joinable()) {
            return false;
        };
        askingIndexingThreadToStop = false;
        indexingRunning = true;
        indexingThread = std::thread([]() {
            TagsManager::indexingWorker();
        });
        return true;
    } catch(const std::exception& e) {
        indexingRunning = false;
        std::cerr << e.what() << std::endl;
        return false;
    };
};

bool TagsManager::shutdown() {
    try {
        askingIndexingThreadToStop = true;
        if (indexingThread.joinable()) {
            indexingThread.join();
        };
        indexingRunning = false;
        return true;
    } catch(const std::exception& e) {
        std::cerr << e.what() << std::endl;
        askingIndexingThreadToStop = false;
        return false;
    };
};

bool TagsManager::watchProject(
    const std::string& projectFolderP
) {

    if (projectFolderP.empty()) {
        return false;
    };

    {
        std::lock_guard<std::mutex> lock(projectFolderMutex);
        projectFolder = projectFolderP;
    }

    return true;

};

void TagsManager::stopWatching() {
    {
        std::lock_guard<std::mutex> lock(projectFolderMutex);
        projectFolder = "";
    }
};

void TagsManager::indexingWorker() {

    try {

        std::queue<std::string> directories = {};
        std::unordered_set<std::string> foundFiles;

        while (true) {

            foundFiles.clear();

            std::string currentProjectFolder = "";

            {
                std::lock_guard<std::mutex> lock(projectFolderMutex);
                currentProjectFolder = projectFolder;
            };

            if (currentProjectFolder.empty()) {
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(4000)
                );
                continue;
            };

            directories.push(currentProjectFolder);

            bool allDirectoriesScanned = true;

            while (!directories.empty()) {

                if (askingIndexingThreadToStop) {
                    std::cout << "Stopping index worker";
                    return;
                };

                const std::string currentDirectory = directories.front();
                directories.pop();

                uv_fs_t scanDirectoryRequest = {};

                int result = uv_fs_scandir(
                    nullptr,
                    &scanDirectoryRequest,
                    currentDirectory.c_str(),
                    0,
                    nullptr
                );

                if (result < 0) {
                    std::cerr << "Failed to scan directory: " << currentDirectory << ": " << uv_strerror(result) << std::endl;
                    allDirectoriesScanned = false;
                    uv_fs_req_cleanup(&scanDirectoryRequest);
                    continue;
                };

                uv_dirent_t entry;

                while (true) {

                    result = uv_fs_scandir_next(&scanDirectoryRequest, &entry);

                    if (result == UV_EOF) {
                        break;
                    };

                    if (result < 0) {
                        std::cerr << "Directory scan error: " << uv_strerror(result) << std::endl;
                        allDirectoriesScanned = false;
                        break;
                    };

                    const std::string name = entry.name;

                    // Ignore special entries and common generated directories.

                    if (name == "." || name == "..") {
                        continue;
                    };

                    if (entry.type == UV_DIRENT_DIR) {

                        {
                            std::lock_guard<std::mutex> lock(excludedDirectorySetMutex);
                            if (excludedDirectorySet.find(name) != excludedDirectorySet.end()) {
                                continue;
                            };
                        };

                        directories.push(currentDirectory + "/" + name);

                    } else if (entry.type == UV_DIRENT_FILE) {

                        const std::string filePath = currentDirectory + "/" + name;

                        if (!isSupportedFile(filePath)) {
                            continue;
                        };

                        foundFiles.insert(filePath);

                        uv_fs_t fileStatusRequest;

                        const int result = uv_fs_stat(
                            nullptr,
                            &fileStatusRequest,
                            filePath.c_str(),
                            nullptr
                        );

                        if (result != 0) {
                            std::cerr << "Failed to scan file '" << filePath << "': " << uv_strerror(result) << std::endl;
                            allDirectoriesScanned = false;
                            uv_fs_req_cleanup(&fileStatusRequest);
                            continue;
                        };

                        FileMetadata foundFileMetadata = {};

                        const uv_stat_t& info = fileStatusRequest.statbuf;
                        foundFileMetadata.fileSize = info.st_size;
                        foundFileMetadata.modifiedTime = info.st_mtim.tv_sec;

                        bool fileChanged = true;

                        auto fileMetadataHashMapIt = fileMetadataHashMap.find(filePath);

                        if (fileMetadataHashMapIt != fileMetadataHashMap.end()) {
                            fileChanged = fileMetadataHashMapIt->second != foundFileMetadata;
                        };

                        fileMetadataHashMap[filePath] = foundFileMetadata;

                        if (fileChanged) {
                            languages::LanguageIndexer languageIndexer = languages::LanguageIndexer::getLanguageIndexer(filePath);
                            std::string sourceCode = helpers::readFile(filePath);
                            Tags newTags = languageIndexer.getTags(sourceCode);
                            {
                                std::lock_guard<std::mutex> lock(tagsMutex);
                                tags.erase(
                                    std::remove_if(
                                        tags.begin(),
                                        tags.end(),
                                        [filePath](const Tag& tag) -> bool {
                                            return filePath == tag.filePath;
                                        }
                                    ),
                                    tags.end()
                                );
                                tags.insert(
                                    tags.end(),
                                    newTags.cbegin(),
                                    newTags.cend()
                                );
                            };
                        };

                        uv_fs_req_cleanup(&fileStatusRequest);

                    };

                };

                uv_fs_req_cleanup(&scanDirectoryRequest);

            };

            // Only clean up if every directory was scanned successfully.
            if (allDirectoriesScanned) {

                std::vector<std::string> deletedFiles;

                for (auto it = fileMetadataHashMap.begin(); it != fileMetadataHashMap.end();) {

                    auto& fileMetadataKeyValue = *it;

                    const std::string& fileMetadataFilePath = fileMetadataKeyValue.first;
                    FileMetadata& fileMetadata = fileMetadataKeyValue.second;

                    if (foundFiles.find(fileMetadataFilePath) == foundFiles.end()) {
                        deletedFiles.push_back(fileMetadataFilePath);
                        it = fileMetadataHashMap.erase(it);
                    } else {
                        ++it;
                    };
                }

                // Remove tags belonging to deleted files.
                if (!deletedFiles.empty()) {
                    std::lock_guard<std::mutex> lock(tagsMutex);
                    tags.erase(
                        std::remove_if(
                            tags.begin(),
                            tags.end(),
                            [&deletedFiles](const Tag& tag) {
                                return std::find(
                                    deletedFiles.begin(),
                                    deletedFiles.end(),
                                    tag.filePath
                                ) != deletedFiles.end();
                            }
                        ),
                        tags.end()
                    );
                }
            }

            std::this_thread::sleep_for(
                std::chrono::milliseconds(4000)
            );

        };
    } catch (const std::exception& e) {
        std::cerr << "Indexing worker encountered an error: " << e.what() << std::endl;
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

std::string TagsManager::tagsToString() {
    std::string resultString = "";
    {
        std::lock_guard<std::mutex> lock(tagsMutex);
        resultString = tags.toString();
    }
    return resultString;
};
