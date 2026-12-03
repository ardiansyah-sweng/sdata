#include "DataGenerator.h"

#include <cstdlib>
#include <ctime>
#include <set>
#include <fstream>

using namespace std;

vector<Book> DataGenerator::generateBooks()
{
    srand((unsigned)time(nullptr));

    // Jumlah buku antara 100 - 1000
    int totalBook = rand() % 901 + 100;

    vector<Book> books;

    // Agar kode buku tidak ada yang sama
    set<int> usedCode;

    vector<string> titleList =
    {
        "Algoritma",
        "Struktur Data",
        "Pemrograman C++",
        "Basis Data",
        "Sistem Operasi",
        "Jaringan Komputer",
        "Kecerdasan Buatan",
        "Machine Learning",
        "Pemrograman Web",
        "Android",
        "Cloud Computing",
        "Keamanan Siber",
        "Data Mining",
        "Rekayasa Perangkat Lunak",
        "Pemrograman Python",
        "Pemrograman Java",
        "Internet of Things",
        "Komputasi Paralel",
        "Computer Vision",
        "Pemrograman Mobile"
    };

    vector<string> authorList =
    {
        "Budi Santoso",
        "Andi Wijaya",
        "Ahmad Fauzi",
        "Siti Rahma",
        "Dewi Lestari",
        "Rudi Hartono",
        "Agus Saputra",
        "Rina Marlina",
        "Fajar Nugroho",
        "Yusuf Hidayat",
        "Hendra Kurniawan",
        "Nur Aisyah",
        "Dian Prasetyo",
        "Arif Setiawan",
        "Rizki Maulana"
    };

    while ((int)books.size() < totalBook)
    {
        int code = rand() % 9000 + 1000;

        if (usedCode.count(code))
            continue;

        usedCode.insert(code);

        Book b;

        b.code = code;

        b.title =
            titleList[rand() % titleList.size()] +
            " Vol." +
            to_string(rand() % 10 + 1);

        b.author =
            authorList[rand() % authorList.size()];

        books.push_back(b);
    }

    return books;
}

void DataGenerator::saveToJson(
    const std::vector<Book>& books,
    const std::string& filename)
{
    std::ofstream file(filename);

    if (!file.is_open())
    {
        return;
    }

    file << "[" << std::endl;

    for (size_t i = 0; i < books.size(); i++)
    {
        file << "  {" << std::endl;
        file << "    \"code\": " << books[i].code << "," << std::endl;
        file << "    \"title\": \"" << books[i].title << "\"," << std::endl;
        file << "    \"author\": \"" << books[i].author << "\"" << std::endl;
        file << "  }";

        if (i != books.size() - 1)
            file << ",";

        file << std::endl;
    }

    file << "]" << std::endl;

    file.close();
}