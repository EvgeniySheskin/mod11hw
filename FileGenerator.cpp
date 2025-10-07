#include "FileGenerator.h"
#include <iostream>

// Простая реализация удаления файла для C++14
bool removeFile(const std::string& filename) {
    return std::remove(filename.c_str()) == 0;
}

void FileGenerator::Generate() {
    std::cout << "Генерация файла " << m_Filename << " (" << m_TotalNumbers << " чисел)...\n";

    std::ofstream file(m_Filename, std::ios::binary | std::ofstream::trunc);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось создать файл " + m_Filename);
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dis(std::numeric_limits<int>::min(),
        std::numeric_limits<int>::max());

    std::vector<int> buffer(m_ChunkSize);
    size_t remaining = m_TotalNumbers;

    while (remaining > 0) {
        size_t current_chunk = std::min(m_ChunkSize, remaining);
        for (size_t i = 0; i < current_chunk; ++i) {
            buffer[i] = dis(gen);
        }
        file.write(reinterpret_cast<const char*>(buffer.data()),
            current_chunk * sizeof(int));
        remaining -= current_chunk;

        if (m_TotalNumbers - remaining > 0 && (m_TotalNumbers - remaining) % (m_ChunkSize * 10) == 0) {
            std::cout << "Сгенерировано: " << (m_TotalNumbers - remaining) << " чисел\n";
        }
    }

    file.close();
    std::cout << "Файл сгенерирован успешно!\n";
}