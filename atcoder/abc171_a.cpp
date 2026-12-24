#include <bits/stdc++.h>
// Simple program to check if input character is uppercase or lowercase
// and print 'A' for uppercase, 'a' for lowercase.

int main() {
    char c;
    std::cin >> c;
    if ('A' <= c && c <= 'Z') {
        std::cout << 'A' << std::endl;
    } else {
        std::cout << 'a' << std::endl;
    }
    return 0;
}
