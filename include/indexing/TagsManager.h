
#pragma once

#include "Tags.h"

#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <unordered_set>
#include <atomic>

struct FileMetadata {
    uint64_t fileSize;
    uint64_t modifiedTime;
    bool operator==(const FileMetadata& other) const {
        return (fileSize == other.fileSize && modifiedTime == other.modifiedTime);
    };
    bool operator!=(const FileMetadata& other) const {
        return !(*this == other);
    };
};

class TagsManager {

private:

    static std::mutex projectFolderMutex;
    static std::string projectFolder;

    static std::unordered_map<std::string, FileMetadata> fileMetadataHashMap;

    static std::mutex tagsMutex;
    static Tags tags;

    static std::mutex excludedDirectorySetMutex;
    static std::unordered_set<std::string> excludedDirectorySet;

    static std::thread indexingThread;
    static bool indexingRunning;

    static std::atomic<bool> askingIndexingThreadToStop;

    static bool isSupportedFile(
        const std::string& filePath
    );

    static void indexingWorker();

public:

    TagsManager() = delete;
    TagsManager(const TagsManager&) = delete;
    TagsManager& operator=(const TagsManager&) = delete;

    static bool init();

    static bool shutdown();

    static bool watchProject(
        const std::string& projectFolderP
    );

    static void stopWatching();

    static std::string tagsToString();

};
