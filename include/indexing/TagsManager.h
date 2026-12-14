
#pragma once

#include "Tags.h"

#include <string>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <unordered_map>

#include <uv.h>

class TagsManager {

private:

    static std::mutex projectFolderMutex;
    static std::string projectFolder;

    static std::unordered_map<std::string, std::string> fileHashMap;

    static std::mutex tagsMutex;
    static Tags tags;

    static std::thread indexingThread;
    static bool indexingRunning;

    static bool isSupportedFile(
        const std::string& filePath
    );

    static void indexingWorker();

public:

    TagsManager() = delete;
    TagsManager(const TagsManager&) = delete;
    TagsManager& operator=(const TagsManager&) = delete;

    static bool init();

    static bool watchProject(
        const std::string& projectFolderP
    );

    static void stopWatching();

    static std::string tagsToString();

};
