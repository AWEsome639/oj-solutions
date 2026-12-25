#include <bits/stdc++.h>
// Sum of first N natural numbers
int main() {
    int N;
    std::cin >> N;
    // Use formula: sum = N * (N + 1) / 2
    int sum = N * (N + 1) / 2;
    std::cout << sum << std::endl;
    return 0;
}
