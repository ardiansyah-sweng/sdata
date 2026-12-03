#include <iostream>

int main() {

    int x = 5; //4 bytes memori (0x1000, 0x1001, 0x1002, 0x1003)
    char huruf; //1 byte memori (0x1007)

    huruf = 'A';
    std::cout << "Nilai x: " << x << std::endl;
    std::cout << "Nilai huruf: " << huruf << std::endl;

    return 0;
}
