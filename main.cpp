#include <iostream>
#include "Binary/Binary.h"

int main() {
    Binary a("1011");
    Binary b("0011");

    Binary sum = a + b;
    Binary diff = a - b;

    std::cout << "a: " << a.toString() << "\n";
    std::cout << "b: " << b.toString() << "\n";
    std::cout << "a+b: " << sum.toString() << "\n";
    std::cout << "a-b: " << diff.toString() << "\n";

    return 0;
}
