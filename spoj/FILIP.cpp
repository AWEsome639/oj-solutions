#include <bits/stdc++.h>
// FILIP - Filip
// Read two 3-digit numbers as strings, reverse them, compare numerically, output the larger reversed

int main() {
    std::string a, b;
    std::cin >> a >> b;
    std::reverse(a.begin(), a.end());
    std::reverse(b.begin(), b.end());
    if (a > b) {
        std::cout << a << '\n';
    } else {
        std::cout << b << '\n';
    }
    return 0;
}
