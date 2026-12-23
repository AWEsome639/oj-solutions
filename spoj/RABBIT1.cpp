#include <bits/stdc++.h>
using namespace std;

// Return {F(n), F(n + 1)} modulo mod
pair<long long, long long> fib(long long n, long long mod) {
    if (n == 0) return {0, 1};

    pair<long long, long long> p = fib(n >> 1, mod);
    long long a = p.first;
    long long b = p.second;

    long long c = (a * ((2 * b - a + mod) % mod)) % mod;
    long long d = (a * a + b * b) % mod;

    if (n & 1) return {d, (c + d) % mod};
    return {c, d};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int C;
    cin >> C;

    while (C--) {
        long long N, M;
        cin >> N >> M;

        long long boxSize = 1LL << M;

        // Total number of couples after N months is F(N + 1).
        // The number left unboxed is that total modulo boxSize.
        long long total = fib(N + 1, boxSize).first;

        cout << total % boxSize << '\n';
    }

    return 0;
}
