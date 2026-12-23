#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;
const long long G = 3;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

void ntt(vector<long long>& a, bool invert) {
    int n = (int)a.size();

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        long long wlen = modpow(G, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);

        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len >> 1;
            for (int j = 0; j < half; ++j) {
                long long u = a[i + j];
                long long v = a[i + j + half] * w % MOD;

                a[i + j] = (u + v) % MOD;
                a[i + j + half] = (u - v + MOD) % MOD;
                w = w * wlen % MOD;
            }
        }
    }

    if (invert) {
        long long inv_n = modpow(n, MOD - 2);
        for (int i = 0; i < n; ++i) {
            a[i] = a[i] * inv_n % MOD;
        }
    }
}

vector<long long> convolution(const vector<long long>& a, const vector<long long>& b) {
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;

    vector<long long> fa = a, fb = b;
    fa.resize(n);
    fb.resize(n);

    ntt(fa, false);
    ntt(fb, false);

    for (int i = 0; i < n; ++i) {
        fa[i] = fa[i] * fb[i] % MOD;
    }

    ntt(fa, true);
    fa.resize(need);
    return fa;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    vector<long long> ms(n + 1, 0);

    for (int c = 0; c < 3; ++c) {
        vector<long long> a(n, 0), b(n, 0);

        for (int i = 0; i < n; ++i) {
            if (s[i] == char('a' + c)) a[i] = 1;
        }
        for (int i = 0; i < n; ++i) {
            b[i] = a[n - 1 - i];
        }

        vector<long long> corr = convolution(a, b);

        for (int i = 1; i < n; ++i) {
            ms[i] += corr[n - 1 - i];
        }
    }

    long long best = 0;
    for (int i = 1; i <= n; ++i) {
        if (ms[i] > best) best = ms[i];
    }

    cout << best << '\n';

    bool first = true;
    for (int i = 1; i <= n; ++i) {
        if (ms[i] == best) {
            if (!first) cout << ' ';
            cout << i;
            first = false;
        }
    }
    cout << '\n';

    return 0;
}
