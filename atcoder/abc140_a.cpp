#include <bits/stdc++.h>
// Simple solution: Each of the 3 positions can be any digit from 1 to N
// So total number of passwords is N * N * N = N^3

int main() {
    int N;
    std::cin >> N;
    std::cout << N * N * N << std::endl;
    return 0;
}
