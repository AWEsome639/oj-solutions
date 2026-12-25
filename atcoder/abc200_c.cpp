#include <bits/stdc++.h>
// Count pairs (i, j) with i < j and A_i - A_j is a multiple of 200

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // cnt[r] = number of elements with remainder r mod 200
    std::vector<long long> cnt(200, 0);
    for (int i = 0; i < N; ++i) {
        int r = A[i] % 200;
        cnt[r]++;
    }

    long long ans = 0;
    // For each remainder, count the number of pairs
    for (int r = 0; r < 200; ++r) {
        if (cnt[r] >= 2) {
            ans += cnt[r] * (cnt[r] - 1) / 2;
        }
    }

    std::cout << ans << '\n';
    return 0;
}
