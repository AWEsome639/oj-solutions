#include <bits/stdc++.h>
using namespace std;

long long n, p;
vector<long long> fact, invfact;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % p;
        a = a * a % p;
        e >>= 1;
    }
    return r;
}

void precompute_fact(long long m) {
    fact.resize(m + 1);
    invfact.resize(m + 1);
    fact[0] = 1;
    for (long long i = 1; i <= m; ++i) fact[i] = fact[i - 1] * i % p;
    invfact[m] = modpow(fact[m], p - 2);
    for (long long i = m; i >= 1; --i) invfact[i - 1] = invfact[i] * i % p;
}

long long C_small(long long a, long long b) {
    if (b < 0 || b > a) return 0;
    return fact[a] * invfact[b] % p * invfact[a - b] % p;
}

long long C_lucas(long long a, long long b) {
    if (b < 0 || b > a) return 0;
    if (a < p && b < p) return C_small(a, b);
    return C_lucas(a / p, b / p) * C_small(a % p, b % p) % p;
}

long long C(long long a, long long b) {
    if (p <= n) return C_lucas(a, b);
    return C_small(a, b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> p;
    long long lim = min(n, p - 1);
    precompute_fact(lim);
    vector<long long> sz(n + 1, 0);
    for (long long i = n; i >= 1; --i) {
        sz[i] = 1;
        if (2 * i <= n) sz[i] += sz[2 * i];
        if (2 * i + 1 <= n) sz[i] += sz[2 * i + 1];
    }
    vector<long long> f(n + 1, 0);
    for (long long i = n; i >= 1; --i) {
        long long left = (2 * i <= n) ? sz[2 * i] : 0;
        long long right = (2 * i + 1 <= n) ? sz[2 * i + 1] : 0;
        long long ways = C(sz[i] - 1, left);
        if (2 * i <= n) ways = ways * f[2 * i] % p;
        if (2 * i + 1 <= n) ways = ways * f[2 * i + 1] % p;
        f[i] = ways;
    }
    cout << f[1] % p << "\n";
    return 0;
}
