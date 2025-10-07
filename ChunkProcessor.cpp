#include "ChunkProcessor.h"
#include <fstream>
#include <iostream>
#include <filesystem>

std::string ChunkProcessor::CreateTempFilename(size_t index) const {
    return "temp_chunk_" + std::to_string(index) + ".dat";
}

void ChunkProcessor::SortAndSaveChunk(const std::vector<int>& chunk, const std::string& filename) {
    std::vector<int> sorted_chunk = chunk;
    std::sort(sorted_chunk.begin(), sorted_chunk.end());

    std::ofstream temp_file(filename, std::ios::binary | std::ofstream::trunc);
    if (!temp_file.is_open()) {
        throw std::runtime_error("Не удалось создать временный файл " + filename);
    }

    temp_file.write(reinterpret_cast<const char*>(sorted_chunk.data()),
        sorted_chunk.size() * sizeof(int));
    temp_file.close();
}

std::vector<std::string> ChunkProcessor::CreateSortedChunks(const std::string& input_file) {
    std::cout << "Создание отсортированных чанков...\n";

    std::ifstream file(input_file, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть входной файл");
    }

    std::vector<std::string> temp_files;
    std::vector<int> buffer(m_ChunkSize);
    size_t chunk_index = 0;

    while (!file.eof()) {
        file.read(reinterpret_cast<char*>(buffer.data()), m_ChunkSize * sizeof(int));
        size_t bytes_read = file.gcount();
        size_t elements_read = bytes_read / sizeof(int);

        if (elements_read == 0) break;

        buffer.resize(elements_read);
        std::string temp_filename = CreateTempFilename(chunk_index);
        SortAndSaveChunk(buffer, temp_filename);

        temp_files.push_back(temp_filename);
        chunk_index++;
        buffer.resize(m_ChunkSize);
    }

    file.close();
    std::cout << "Создано " << temp_files.size() << " отсортированных чанков\n";
    return temp_files;
}