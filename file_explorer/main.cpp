#include <iostream>
#include <fstream>
#include <vector>
#include "Book.h"

using namespace std;

const string fileName = "books.json";


bool fileExists(const std::string& filename)
{
    std::ifstream file(filename);

    return file.good();
}

int main()
{
    if (!fileExists(fileName))
    {
        std::cout << "books.json belum ada." << endl;
        std::cout << "Membangkitkan data..." << endl;

        vector<Book> books =
            DataGenerator::generateBooks();

        DataGenerator::saveToJson(
            books,
            fileName);

        cout << "books.json berhasil dibuat."
            << endl;
    }
    else
    {
        cout << "books.json ditemukan."
            << endl;
    }

    return 0;
}