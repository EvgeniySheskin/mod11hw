#pragma once
#include <string>
#include <vector>

class ExternalSorter 
{
private:
    size_t m_ChunkSize;

public:
    explicit ExternalSorter(size_t chunk_size = 1000000) : m_ChunkSize(chunk_size) {}

    void Sort(const std::string& input_file, const std::string& output_file);

private:
    std::string CreateMergedFilename(int pass, size_t part) const;
};