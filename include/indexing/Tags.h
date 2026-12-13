
#pragma once

#include <vector>
#include <string>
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

        static std::string projectFolder;

        static std::thread loopThread;

        static uv_loop_t loop;
        static uv_fs_event_t folderWatcher;

        static bool loopInitialized;
        static bool watcherInitialized;
        static bool shutdownInitialized;

        static uv_async_t shutdownHandle;

        static std::vector<Tag> tags;

        static void onShutdown(uv_async_t* handle);

        static void onFolderChanged(
            uv_fs_event_t* handle,
            const char* filename,
            int events,
            int status
        );

        static void updateFile(const std::string& filePath);

    public:

        Tags() = delete;
        Tags(const Tags&) = delete;
        Tags& operator=(const Tags&) = delete;

        static bool registerProjectFolderWatcher(
            const std::string& projectFolder
        );

        static void stopProjectFolderWatcher();

};
