#include <bits/stdc++.h>
// Count the number of pairs (i, j) with i < j and A_i != A_j

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // Read input
    int N;
    std::cin >> N;
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // Count frequency of each value
    std::unordered_map<int, long long> freq;
    for (int x : A) {
        ++freq[x];
    }

    // Total number of pairs (i, j) with i < j
    long long total_pairs = 1LL * N * (N - 1) / 2;

    // Subtract pairs where A_i == A_j
    long long same_pairs = 0;
    for (const auto& p : freq) {
        long long cnt = p.second;
        same_pairs += cnt * (cnt - 1) / 2;
    }

    std::cout << (total_pairs - same_pairs) << '\n';
    return 0;
}
