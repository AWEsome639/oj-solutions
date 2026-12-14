#include <bits/stdc++.h>
using namespace std;

// JLOI2015 equipment purchase: minimum-cost basis of a linear matroid.
// Sort by cost ascending, greedily insert if linearly independent.
// Independence is tested exactly over F_MOD (all input entries are integers),
// avoiding floating point eps issues of Gaussian elimination over doubles.
static const int MOD = 998244353;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            long long x;
            scanf("%lld", &x);
            x %= MOD; if (x < 0) x += MOD;
            a[i][j] = (int)x;
        }
    vector<int> c(n);
    for (int i = 0; i < n; i++) scanf("%d", &c[i]);
    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) {
        if (c[x] != c[y]) return c[x] < c[y];
        return x < y;
    });
    // basis[d] normalized so that basis[d][d] == 1, or empty
    vector<vector<int>> basis(m);
    vector<char> has(m, 0);
    int cnt = 0;
    long long total = 0;
    for (int idx : ord) {
        vector<int> x = a[idx];
        bool ok = false;
        for (int d = 0; d < m; d++) {
            if (x[d] == 0) continue;
            if (!has[d]) {
                long long inv = modpow(x[d], MOD - 2);
                for (int j = d; j < m; j++) x[j] = (int)(x[j] * inv % MOD);
                basis[d] = x;
                has[d] = 1;
                ok = true;
                break;
            }
            int f = x[d];
            for (int j = d; j < m; j++) {
                long long v = x[j] - (long long)f * basis[d][j] % MOD;
                if (v < 0) v += MOD;
                x[j] = (int)v;
            }
        }
        if (ok) { cnt++; total += c[idx]; }
    }
    printf("%d %lld\n", cnt, total);
    return 0;
}
