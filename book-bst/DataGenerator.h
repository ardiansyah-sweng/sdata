#ifndef DATAGENERATOR_H
#define DATAGENERATOR_H

#include <vector>
#include "Book.h"

class DataGenerator
{
public:
    static std::vector<Book> generateBooks();

    static void saveToJson(
        const std::vector<Book>& books,
        const std::string& filename);
};

#endif