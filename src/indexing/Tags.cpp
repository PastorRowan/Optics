
#include "indexing/Tags.h"

#include "helpers.h"

#include <iostream>
#include <memory>
#include <tree_sitter/api.h>

#include <uv.h>

std::thread Tags::loopThread = {};
uv_loop_t Tags::loop = {};
uv_fs_event_t Tags::folderWatcher = {};
bool Tags::loopInitialized = false;
bool Tags::watcherInitialized = false;
bool Tags::shutdownInitialized = false;
uv_async_t Tags::shutdownHandle = {};
std::vector<Tag> Tags::tags = {};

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

    if (!filename) {
        return;
    };

    if (!(events & (UV_CHANGE | UV_RENAME))) {
        return;
    };

    std::string filePath = projectFolder + "/" + filename;

    updateFile(filePath);

};

void Tags::updateFile(const std::string& filePath) {

    const TSLanguage* treeSitterLanguage = helpers::getLanguage(filePath);

    std::unique_ptr<TSParser, decltype(&ts_parser_delete)> parser(nullptr, ts_parser_delete);
    std::unique_ptr<TSTree, decltype(&ts_tree_delete)> tree(nullptr, ts_tree_delete);
    std::unique_ptr<TSQuery, decltype(&ts_query_delete)> query(nullptr, ts_query_delete);
    std::unique_ptr<TSQueryCursor, decltype(&ts_query_cursor_delete)> queryCursor(nullptr, ts_query_cursor_delete);

    // Create parser.
    parser.reset(ts_parser_new());

    if (!parser) {
        throw std::runtime_error("Failed to create Tree-sitter parser");
    };

    // Set language.
    if (!ts_parser_set_language(parser.get(), treeSitterLanguage)) {
        throw std::runtime_error("Failed to set Tree-sitter language");
    };

    // Compile schemes query.
    uint32_t errorOffset = 0;
    TSQueryError errorType = TSQueryErrorNone;

    query.reset(
        ts_query_new(
            treeSitterLanguage,
            queryValue.c_str(),
            static_cast<uint32_t>(queryValue.size()),
            &errorOffset,
            &errorType
        )
    );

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

    shutdownHandle.data = nullptr;
    folderWatcher.data = nullptr;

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
