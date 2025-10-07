#include "SortValidator.h"
#include <fstream>
#include <iostream>

bool SortValidator::VerifySorted(const std::string& filename) 
{
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return false;

    int prev, current;
    if (!file.read(reinterpret_cast<char*>(&prev), sizeof(int))) 
    {
        return true;
    }

    while (file.read(reinterpret_cast<char*>(&current), sizeof(int))) 
    {
        if (prev > current) 
        {
            file.close();
            return false;
        }
        prev = current;
    }

    file.close();
    return true;
}