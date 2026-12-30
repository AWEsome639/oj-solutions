#include <bits/stdc++.h>

int main() {
    int t;
    if (std::scanf("%d", &t) != 1) return 0;
    while (t--) {
        int N, L;
        std::scanf("%d %d", &N, &L);

        long double answer = 1.0L;

        // The expected number of nodes is:
        // 1 + sum over d = 1..L of 2^d * (1 - (1 - 2^(-d))^N)
        // Use log1p/expm1 to avoid cancellation for large d.
        for (int d = 1; d <= L; ++d) {
            long double x = std::ldexp(1.0L, -d);
            long double a = static_cast<long double>(N) * std::log1p(-x);
            long double term = -std::expm1(a) / x;
            answer += term;
        }

        std::printf("%.2Lf\n", answer);
    }
    return 0;
}
