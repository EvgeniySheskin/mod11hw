#include "FileMerger.h"
#include <fstream>
#include <iostream>
#include <sys/stat.h> // для fileExists

#ifdef _WIN64
#include <io.h>
#define ACCESS _access
#define F_OK 0
#else
#include <unistd.h>
#define ACCESS access
#define F_OK 0
#endif

bool FileMerger::FileExists(const std::string& filename) 
{
    return ACCESS(filename.c_str(), F_OK) == 0;
}

bool FileMerger::RemoveFile(const std::string& filename) 
{
    if (!FileExists(filename)) 
    {
        return true; // Файл уже не существует - считаем успехом
    }
    return std::remove(filename.c_str()) == 0;
}

bool FileMerger::SafeRename(const std::string& old_name, const std::string& new_name) 
{
    if (!FileExists(old_name)) 
    {
        return false; // Исходный файл не существует
    }

    // Если целевой файл существует, удаляем его сначала
    if (FileExists(new_name)) 
    {
        if (!RemoveFile(new_name)) 
        {
            std::cerr << "Предупреждение: не удалось удалить существующий файл " << new_name << "\n";
            return false;
        }
    }

    // Теперь безопасно переименовываем
    return std::rename(old_name.c_str(), new_name.c_str()) == 0;
}

void FileMerger::MergeTwoFiles(const std::string& file1, const std::string& file2, const std::string& output) 
{
    std::ifstream f1(file1, std::ios::binary);
    std::ifstream f2(file2, std::ios::binary);
    std::ofstream out(output, std::ios::binary | std::ofstream::trunc);

    if (!f1.is_open() || !f2.is_open() || !out.is_open()) 
    {
        throw std::runtime_error("Ошибка при открытии файлов для слияния");
    }

    int num1, num2;
    bool has_num1 = false, has_num2 = false;

    if (f1.read(reinterpret_cast<char*>(&num1), sizeof(int))) 
    {
        has_num1 = true;
    }
    if (f2.read(reinterpret_cast<char*>(&num2), sizeof(int))) 
    {
        has_num2 = true;
    }

    while (has_num1 && has_num2) 
    {
        if (num1 <= num2) 
        {
            out.write(reinterpret_cast<const char*>(&num1), sizeof(int));
            has_num1 = static_cast<bool>(f1.read(reinterpret_cast<char*>(&num1), sizeof(int)));
        }
        else {
            out.write(reinterpret_cast<const char*>(&num2), sizeof(int));
            has_num2 = static_cast<bool>(f2.read(reinterpret_cast<char*>(&num2), sizeof(int)));
        }
    }

    while (has_num1) 
    {
        out.write(reinterpret_cast<const char*>(&num1), sizeof(int));
        has_num1 = static_cast<bool>(f1.read(reinterpret_cast<char*>(&num1), sizeof(int)));
    }

    while (has_num2) 
    {
        out.write(reinterpret_cast<const char*>(&num2), sizeof(int));
        has_num2 = static_cast<bool>(f2.read(reinterpret_cast<char*>(&num2), sizeof(int)));
    }

    f1.close();
    f2.close();
    out.close();
}

void FileMerger::CleanupFiles(const std::vector<std::string>& filenames) 
{
    for (const auto& filename : filenames) 
    {
        if (FileExists(filename)) 
        {
            if (!RemoveFile(filename)) 
            {
                std::cerr << "Предупреждение: не удалось удалить файл " << filename << "\n";
            }
        }
    }
}