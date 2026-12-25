#include <bits/stdc++.h>
// Simple solution: use as many 500-yen coins as possible, pay the rest with 1-yen coins
int main() {
    int N, A;
    std::cin >> N >> A;
    int rem = N % 500; // remainder to be paid with 1-yen coins
    if (rem <= A) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
    return 0;
}
