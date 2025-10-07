#include "ExternalSorter.h"
#include "ChunkProcessor.h"
#include "FileMerger.h"
#include <iostream>

std::string ExternalSorter::CreateMergedFilename(int pass, size_t part) const 
{
    return "merged_pass_" + std::to_string(pass) + "_part_" + std::to_string(part) + ".dat";
}

void ExternalSorter::Sort(const std::string& input_file, const std::string& output_file) 
{
    ChunkProcessor processor(m_ChunkSize);
    auto temp_files = processor.CreateSortedChunks(input_file);

    if (temp_files.empty()) 
    {
        throw std::runtime_error("Нет данных для сортировки");
    }

    if (temp_files.size() == 1) 
    {
        // Используем безопасное переименование
        if (!FileMerger::SafeRename(temp_files[0], output_file)) 
        {
            throw std::runtime_error("Не удалось переименовать файл: " + temp_files[0] + " -> " + output_file);
        }
        return;
    }

    std::vector<std::string> current_files = temp_files;
    int pass = 1;

    while (current_files.size() > 1) 
    {
        std::cout << "Проход " << pass << ": слияние " << current_files.size() << " файлов...\n";
        std::vector<std::string> next_files;

        for (size_t i = 0; i < current_files.size(); i += 2) {
            if (i + 1 < current_files.size()) 
            {
                std::string merged_file = CreateMergedFilename(pass, i / 2);
                FileMerger::MergeTwoFiles(current_files[i], current_files[i + 1], merged_file);
                next_files.push_back(merged_file);

                // Очистка исходных файлов
                FileMerger::CleanupFiles({ current_files[i], current_files[i + 1] });
            }
            else 
            {
                next_files.push_back(current_files[i]);
            }
        }

        current_files = next_files;
        pass++;
    }

    // Безопасное переименование финального файла
    if (!FileMerger::SafeRename(current_files[0], output_file)) 
    {
        throw std::runtime_error("Не удалось переименовать финальный файл: " + current_files[0] + " -> " + output_file);
    }
    std::cout << "Сортировка завершена! Результат сохранен в " << output_file << "\n";
}