#include <bits/stdc++.h>
// GENCHESS - Generalized Chess
// For each input N, output N^2 (number of squares on N x N chessboard)

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    while (true) {
        int N;
        std::cin >> N;
        if (N == 0) break;
        long long ans = 1LL * N * N;
        std::cout << ans << '\n';
    }
    return 0;
}
