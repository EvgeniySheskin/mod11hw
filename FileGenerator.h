#pragma once
#include <string>
#include <fstream>
#include <random>
#include <vector>
#include <limits>

class FileGenerator {
private:
    size_t m_TotalNumbers;
    size_t m_ChunkSize;
    std::string m_Filename;

public:
    FileGenerator(const std::string& filename, size_t total_numbers, size_t chunk_size = 1000000)
        : m_Filename(filename), m_TotalNumbers(total_numbers), m_ChunkSize(chunk_size) {
    }

    void Generate();
};