#pragma once
#include <string>
#include <vector>
#include <algorithm>

class ChunkProcessor 
{
private:
    size_t m_ChunkSize;

public:
    explicit ChunkProcessor(size_t chunk_size = 1000000) : m_ChunkSize(chunk_size) {}

    std::vector<std::string> CreateSortedChunks(const std::string& input_file);

private:
    std::string CreateTempFilename(size_t index) const;
    void SortAndSaveChunk(const std::vector<int>& chunk, const std::string& filename);
};