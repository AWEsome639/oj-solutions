#include <bits/stdc++.h>
// Simple solution: output "ABC" if N <= 999, else "ABD"
int main() {
    int N;
    std::cin >> N;
    if (N <= 999) {
        std::cout << "ABC" << std::endl;
    } else {
        std::cout << "ABD" << std::endl;
    }
    return 0;
}
