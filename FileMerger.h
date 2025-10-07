#pragma once
#include <string>
#include <vector>

class FileMerger {
public:
    static void MergeTwoFiles(const std::string& file1, const std::string& file2, const std::string& output);
    static void CleanupFiles(const std::vector<std::string>& filenames);
    static bool FileExists(const std::string& filename);
    static bool SafeRename(const std::string& old_name, const std::string& new_name);
    static bool RemoveFile(const std::string& filename);
};