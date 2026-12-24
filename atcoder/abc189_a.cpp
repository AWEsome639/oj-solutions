#include <bits/stdc++.h>
// Simple slot machine win checker
// Input: three uppercase letters
// Output: "Won" if all are the same, else "Lost"

int main() {
    char c1, c2, c3;
    std::cin >> c1 >> c2 >> c3;
    if (c1 == c2 && c2 == c3) {
        std::cout << "Won" << std::endl;
    } else {
        std::cout << "Lost" << std::endl;
    }
    return 0;
}
