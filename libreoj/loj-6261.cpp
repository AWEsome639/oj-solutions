#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int G = 3;

long long powmod(long long a, long long e, long long mod) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % mod; a = a * a % mod; e >>= 1; }
    return r;
}

void ntt(vector<int> &a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = powmod(G, (MOD - 1) / len, MOD);
        if (invert) w = powmod(w, MOD - 2, MOD);
        for (int i = 0; i < n; i += len) {
            long long wn = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j], v = (int)(a[i + j + len / 2] * wn % MOD);
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                wn = wn * w % MOD;
            }
        }
    }
    if (invert) {
        int invn = powmod(n, MOD - 2, MOD);
        for (int &x : a) x = (int)((long long)x * invn % MOD);
    }
}

vector<int> conv(vector<int> a, vector<int> b) {
    int sz = 1;
    while (sz < (int)(a.size() + b.size())) sz <<= 1;
    a.resize(sz); b.resize(sz);
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < sz; i++) a[i] = (int)((long long)a[i] * b[i] % MOD);
    ntt(a, true);
    return a;
}

int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    vector<int> inv(n + 1);
    inv[1] = 1;
    for (int i = 2; i <= n; i++) inv[i] = MOD - (int)(1LL * (MOD / i) * inv[MOD % i] % MOD);

    vector<int> c(n);
    c[0] = 1;
    long long k0 = k % MOD;
    for (int d = 1; d < n; d++) {
        long long num = (k0 + d - 1) % MOD;
        c[d] = (int)((long long)c[d - 1] * num % MOD * inv[d] % MOD);
    }

    vector<int> b = conv(a, c);
    for (int i = 0; i < n; i++) printf("%d\n", b[i]);
    return 0;
}
// Time: O(n log n), Memory: O(n)
