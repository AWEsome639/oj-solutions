#include <bits/stdc++.h>
using namespace std;

static const int MOD = 167772161;
static const int G = 3;

int mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int>& a, bool invert, const vector<int>& roots) {
    int n = (int)a.size();

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        const int* w = roots.data() + len;

        for (int i = 0; i < n; i += len) {
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)((long long)a[i + j + half] * w[j] % MOD);

                int s = u + v;
                if (s >= MOD) s -= MOD;

                int d = u - v;
                if (d < 0) d += MOD;

                a[i + j] = s;
                a[i + j + half] = d;
            }
        }
    }

    if (invert) {
        int inv_n = mod_pow(n, MOD - 2);
        for (int i = 0; i < n; ++i) {
            a[i] = (int)((long long)a[i] * inv_n % MOD);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    int len = 1;
    while (len < 2 * n + 1) len <<= 1;

    vector<int> roots(2 * len, 0), inv_roots(2 * len, 0);

    for (int cur = 2; cur <= len; cur <<= 1) {
        int wlen = mod_pow(G, (MOD - 1) / cur);
        int iwlen = mod_pow(wlen, MOD - 2);

        roots[cur] = 1;
        inv_roots[cur] = 1;

        for (int j = 1; j < (cur >> 1); ++j) {
            roots[cur + j] =
                (int)((long long)roots[cur + j - 1] * wlen % MOD);
            inv_roots[cur + j] =
                (int)((long long)inv_roots[cur + j - 1] * iwlen % MOD);
        }
    }

    vector<int> fact(n + 1), invfact(n + 1);

    fact[0] = 1;
    for (int i = 1; i <= n; ++i) {
        fact[i] = (int)((long long)fact[i - 1] * i % MOD);
    }

    invfact[n] = mod_pow(fact[n], MOD - 2);
    for (int i = n; i >= 1; --i) {
        invfact[i - 1] = (int)((long long)invfact[i] * i % MOD);
    }

    vector<int> a(len, 0), b(len, 0);

    for (int i = 0; i <= n; ++i) {
        int p = (i == 0 ? (n == 0 ? 1 : 0) : mod_pow(i, n));

        a[i] = (int)((long long)p * invfact[i] % MOD);
        b[i] = invfact[i];

        if (i & 1) {
            b[i] = (b[i] == 0 ? 0 : MOD - b[i]);
        }
    }

    ntt(a, false, roots);
    ntt(b, false, roots);

    for (int i = 0; i < len; ++i) {
        a[i] = (int)((long long)a[i] * b[i] % MOD);
    }

    ntt(a, true, inv_roots);

    string out;
    out.reserve((size_t)(n + 1) * 10);

    char buf[16];

    for (int i = 0; i <= n; ++i) {
        if (i) out.push_back(' ');

        int x = a[i];
        int pos = 0;

        if (x == 0) {
            buf[pos++] = '0';
        } else {
            while (x > 0) {
                buf[pos++] = (char)('0' + x % 10);
                x /= 10;
            }
        }

        while (pos > 0) {
            out.push_back(buf[--pos]);
        }
    }

    out.push_back('\n');
    cout << out;

    return 0;
}
