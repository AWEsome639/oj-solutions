#include <bits/stdc++.h>
using namespace std;

// Fast doubling Fibonacci: returns pair {F(n), F(n+1)}
pair<long long, long long> fib(long long n, long long mod) {
    if (n == 0) return {0, 1};
    auto p = fib(n >> 1, mod);
    long long a = p.first, b = p.second;
    long long c = (a * ((2 * b % mod - a + mod) % mod)) % mod;
    long long d = (a * a % mod + b * b % mod) % mod;
    if (n & 1)
        return {d, (c + d) % mod};
    else
        return {c, d};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long MOD = 1000000007;
    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        // D_n = F_{n+1}
        cout << fib(n + 1, MOD).first << '\n';
    }
    return 0;
}
