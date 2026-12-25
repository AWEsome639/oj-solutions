#include <bits/stdc++.h>
// ASCII only comments

int main() {
    long long A, B;
    std::cin >> A >> B;
    // Ensure A < B for simplicity
    if (A > B) std::swap(A, B);
    // We want |A - K| == |B - K|
    // This leads to two cases:
    // 1. A - K == B - K => A == B (impossible, since A != B)
    // 2. A - K == -(B - K) => A - K == K - B => 2K = A + B => K = (A + B) / 2
    // K must be integer, so (A + B) must be even
    if ((A + B) % 2 == 0) {
        std::cout << (A + B) / 2 << std::endl;
    } else {
        std::cout << "IMPOSSIBLE" << std::endl;
    }
    return 0;
}
