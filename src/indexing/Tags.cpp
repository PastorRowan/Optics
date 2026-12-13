
#include "indexing/Tags.h"

#include <iostream>

#include <uv.h>

void Tags::onShutdown(uv_async_t* handle) {

    Tags* tags = static_cast<Tags*>(handle->data);

    if (tags->watcherInitialized) {
        uv_fs_event_stop(&tags->folderWatcher);

        uv_close(
            reinterpret_cast<uv_handle_t*>(&tags->folderWatcher),
            nullptr
        );
    };

    uv_close(
        reinterpret_cast<uv_handle_t*>(&tags->shutdownHandle),
        nullptr
    );

}

void Tags::onFolderChanged(
    uv_fs_event_t* handle,
    const char* filename,
    int events,
    int status
) {

    if (status < 0) {
        std::cerr << "Folder watcher error: " << uv_strerror(status) << '\n';
        return;
    };

    Tags* tags = static_cast<Tags*>(handle->data);

    if (events & UV_RENAME) {
        std::cout << "File renamed, created or deleted: ";
    };

    if (events & UV_CHANGE) {
        std::cout << "File modified: ";
    };

    if (filename) {
        std::cout << filename << '\n';
    } else {
        std::cout << "Unknown filename\n";
    };

    // TODO: Add the affected file to your indexing queue.

};

Tags& Tags::instance() {
    static Tags instance;
    return instance;
};

Tags::Tags() {
    if (uv_loop_init(&loop) == 0) {
        loopInitialized = true;
    };
};

Tags::~Tags() {
    stopProjectFolderWatcher();
};

bool Tags::registerProjectFolderWatcher(
    const std::string& projectFolder
) {

    if (!loopInitialized || watcherInitialized) {
        return false;
    };

    if (uv_fs_event_init(&loop, &folderWatcher) != 0) {
        return false;
    };

    if (uv_async_init(&loop, &shutdownHandle, onShutdown) != 0) {
        uv_close(
            reinterpret_cast<uv_handle_t*>(&folderWatcher),
            nullptr
        );

        uv_run(&loop, UV_RUN_DEFAULT);

        return false;
    };

    shutdownHandle.data = this;
    shutdownInitialized = true;

    folderWatcher.data = this;

    int result = uv_fs_event_start(
        &folderWatcher,
        onFolderChanged,
        projectFolder.c_str(),
        0
    );

    if (result != 0) {

        uv_close(
            reinterpret_cast<uv_handle_t*>(&folderWatcher),
            nullptr
        );

        uv_close(
            reinterpret_cast<uv_handle_t*>(&shutdownHandle),
            nullptr
        );

        uv_run(&loop, UV_RUN_DEFAULT);

        shutdownInitialized = false;
        watcherInitialized = false;

        return false;
    };

    watcherInitialized = true;

    loopThread = std::thread([this]() {
        uv_run(&loop, UV_RUN_DEFAULT);
    });

    return true;

};

void Tags::stopProjectFolderWatcher() {

    if (!loopThread.joinable()) {
        return;
    }

    if (shutdownInitialized) {
        uv_async_send(&shutdownHandle);
    };

    loopThread.join();

    int result = uv_loop_close(&loop);

    if (result == 0) {
        loopInitialized = false;
        watcherInitialized = false;
        shutdownInitialized = false;
    } else {
        std::cerr << "Failed to close event loop: " << uv_strerror(result) << '\n';
    };

};
