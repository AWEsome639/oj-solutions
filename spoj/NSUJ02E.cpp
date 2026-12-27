#include <bits/stdc++.h>

int main() {
    const int MAXN = 1000000;
    std::vector<int> phi(static_cast<std::size_t>(MAXN) + 1);
    for (int i = 0; i <= MAXN; ++i) phi[static_cast<std::size_t>(i)] = i;
    for (int i = 2; i <= MAXN; ++i) {
        if (phi[static_cast<std::size_t>(i)] == i) { // i is prime
            for (int j = i; j <= MAXN; j += i) {
                std::size_t idx = static_cast<std::size_t>(j);
                phi[idx] -= phi[idx] / i;
            }
        }
    }

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    std::string out;
    out.reserve(static_cast<std::size_t>(std::max(t, 0)) * 9);
    for (int k = 0; k < t; ++k) {
        long long n = 0;
        if (!(std::cin >> n)) break;
        if (n < 2) n = 2;
        if (n > MAXN) n = MAXN;
        long long res = static_cast<long long>(phi[static_cast<std::size_t>(n)]) - 1;
        out += std::to_string(res);
        out += '\n';
    }
    std::cout << out;
    return 0;
}
