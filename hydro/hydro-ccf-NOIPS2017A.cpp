#include <bits/stdc++.h>
// Coin Problem (Frobenius Number)
// For two coprime positive integers a, b, the largest amount not representable as ax + by (x,y>=0) is a*b - a - b

int main() {
    long long a, b;
    std::cin >> a >> b;
    std::cout << a * b - a - b << std::endl;
    return 0;
}
