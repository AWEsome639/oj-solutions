#include <bits/stdc++.h>
using namespace std;

long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

long long exgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1;
    long long g = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// return (F_n, F_{n+1}) modulo mod
pair<long long, long long> fib(long long n, long long mod) {
    if (n == 0) return {0, 1 % mod};
    auto p = fib(n >> 1, mod);
    long long a = p.first, b = p.second;
    long long c = a * ((2 * b - a + mod) % mod) % mod;
    long long d = (a * a + b * b) % mod;
    if (n & 1) return {d, (c + d) % mod};
    return {c, d};
}

long long countRange(long long l, long long r, long long t, long long mod) {
    if (mod == 1) return r - l + 1;
    t = ((t % mod) + mod) % mod;
    if (l > r) return 0;
    long long num = l - t;
    long long k = num >= 0 ? (num + mod - 1) / mod : num / mod;
    long long lo = t + k * mod;
    if (lo > r) return 0;
    return (r - lo) / mod + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long i, l, r, k, p, m;
        cin >> i >> l >> r >> k >> p >> m;

        if (p == 1) {
            cout << (r - l + 1) << '\n';
            continue;
        }

        auto fkm2 = fib(k - 2, p);
        long long Fk2 = fkm2.first;      // F_{k-2}
        long long Fk1 = fkm2.second;      // F_{k-1}

        long long A = ((Fk1 % p) + p) % p;
        long long B = ((m - (i % p) * Fk2 % p) % p + p) % p;

        long long g = gcdll(A, p);
        if (B % g != 0) {
            cout << 0 << '\n';
            continue;
        }
        long long A2 = A / g, B2 = B / g, p2 = p / g;
        long long x, y;
        exgcd(A2, p2, x, y);
        x = ((x % p2) + p2) % p2;
        long long t = B2 % p2 * x % p2;
        cout << countRange(l, r, t, p2) << '\n';
    }
    return 0;
}
// Time: O(T log k), Memory: O(log k)
