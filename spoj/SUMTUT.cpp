#include <bits/stdc++.h>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::string out;
    out.reserve(1 << 12);

    for (long long i = 0; i < n; ++i) {
        long long m;
        if (!(std::cin >> m)) break;
        long long sum = 0;
        for (long long j = 0; j < m; ++j) {
            long long x;
            if (!(std::cin >> x)) x = 0;
            sum += x;
        }
        out += std::to_string(sum);
        out += '\n';
    }

    std::cout << out;
    return 0;
}
