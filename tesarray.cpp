#include <iostream>

void test() {
    int *data = new int[10000000000];
    std::cout << "test() alokasi heap 1.000.000 int\n";
    delete[] data;
}

int main() {
    test();

    int *data = new int[3000000];
    std::cout << "main() alokasi heap 3.000.000 int\n";
    data[0] = 42;
    data[2999999] = 84;
    std::cout << "data[0] = " << data[0] << ", data[2999999] = " << data[2999999] << "\n";
    delete[] data;
    return 0;
}