#include "FileGenerator.h"
#include "ExternalSorter.h"
#include "SortValidator.h"
#include "FileMerger.h" // для cleanup
#include <iostream>

const std::string INPUT_FILE = "input.dat";
const std::string OUTPUT_FILE = "output.dat";
const size_t TOTAL_NUMBERS = 5000000; // ~2 GB
const size_t CHUNK_SIZE = 100000;

int main() 
{
    setlocale(LC_ALL, "");
    try 
    {
        // Удаляем существующие файлы, если они есть
        FileMerger::RemoveFile(INPUT_FILE);
        FileMerger::RemoveFile(OUTPUT_FILE);

        // Генерация файла
        FileGenerator generator(INPUT_FILE, TOTAL_NUMBERS, CHUNK_SIZE);
        generator.Generate();

        // Внешняя сортировка
        ExternalSorter sorter(CHUNK_SIZE);
        sorter.Sort(INPUT_FILE, OUTPUT_FILE);

        // Проверка результата
        std::cout << "Проверка сортировки...\n";
        if (SortValidator::VerifySorted(OUTPUT_FILE)) 
        {
            std::cout << "Файл успешно отсортирован!\n";
        }
        else 
        {
            std::cout << "Ошибка: файл не отсортирован!\n";
        }
    }
    catch (const std::exception& e) 
    {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}