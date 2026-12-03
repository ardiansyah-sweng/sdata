#include <iostream>
#include <fstream>
#include <vector>

#include "Book.h"
#include "DataGenerator.h"

const std::string fileName = "books.json";

bool fileExists(const std::string& filename)
{
    std::ifstream file(filename);

    return file.good();
}

int main()
{
    if (!fileExists(fileName))
    {
        std::cout << "books.json belum ada.\n";
        std::cout << "Membangkitkan data...\n";

        std::vector<Book> books =
            DataGenerator::generateBooks();

        DataGenerator::saveToJson(
            books,
            fileName);

        std::cout << "books.json berhasil dibuat.\n";
    }
    else
    {
        std::cout << "books.json ditemukan.\n";
    }

    return 0;
}