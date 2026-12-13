
#pragma once

#include <vector>
#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <cstdint>
#include <thread>

#include <uv.h>

struct Tag {
    std::string name;
    std::string kind;
    std::string scope;
    std::string filePath;
    uint32_t line;
    uint32_t column;
};

class Tags {

    private:

        std::thread loopThread;

        uv_loop_t loop{};
        uv_fs_event_t folderWatcher{};

        bool loopInitialized = false;
        bool watcherInitialized = false;
        bool shutdownInitialized = false;

        uv_async_t shutdownHandle{};

        std::vector<Tag> tags;

        // Files waiting to be reindexed.
        std::queue<std::string> changedFiles;

        // Protects the queue.
        std::recursive_mutex queueMutex;
        std::condition_variable_any queueCondition;

        static void onShutdown(uv_async_t* handle);

        static void onFolderChanged(
            uv_fs_event_t* handle,
            const char* filename,
            int events,
            int status
        );

    public:

        static Tags& instance();

        Tags();
        ~Tags();

        Tags(const Tags&) = delete;
        Tags& operator=(const Tags&) = delete;

        bool registerProjectFolderWatcher(
            const std::string& projectFolder
        );

        void stopProjectFolderWatcher();

};
