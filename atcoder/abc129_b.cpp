#include <bits/stdc++.h>
// Simple prefix sum and brute-force split

int main() {
    int N;
    std::cin >> N;
    std::vector<int> W(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> W[i];
    }
    // Compute prefix sums
    std::vector<int> prefix(N + 1, 0); // prefix[0] = 0
    for (int i = 0; i < N; ++i) {
        prefix[i + 1] = prefix[i] + W[i];
    }
    int total = prefix[N];
    int ans = std::numeric_limits<int>::max();
    // Try all possible T (1 <= T < N)
    for (int T = 1; T < N; ++T) {
        int S1 = prefix[T];
        int S2 = total - S1;
        int diff = std::abs(S1 - S2);
        if (diff < ans) ans = diff;
    }
    std::cout << ans << std::endl;
    return 0;
}
