#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static const int MAXN = 405;

// a[i][0..n-1] holds the original matrix, a[i][n..2n-1] holds the identity.
static long long a[MAXN][2 * MAXN];

// Fast modular exponentiation: b^e mod MOD.
static long long modPow(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long x;
            scanf("%lld", &x);
            a[i][j] = x % MOD;
        }
        for (int j = 0; j < n; ++j) a[i][n + j] = (i == j) ? 1 : 0;
    }

    const int m = 2 * n;

    // Gauss-Jordan elimination on the augmented matrix [A | I].
    for (int col = 0; col < n; ++col) {
        int p = -1;
        for (int i = col; i < n; ++i) {
            if (a[i][col] != 0) {
                p = i;
                break;
            }
        }
        if (p == -1) {
            // No nonzero pivot in this column: matrix is singular.
            puts("No Solution");
            return 0;
        }
        if (p != col) {
            for (int j = 0; j < m; ++j) swap(a[p][j], a[col][j]);
        }

        // Scale the pivot row so that the pivot becomes 1.
        long long inv = modPow(a[col][col], MOD - 2);
        for (int j = 0; j < m; ++j) a[col][j] = a[col][j] * inv % MOD;

        // Eliminate this column from every other row.
        for (int i = 0; i < n; ++i) {
            if (i == col) continue;
            long long f = a[i][col];
            if (f == 0) continue;
            long long *ri = a[i];
            const long long *rc = a[col];
            for (int j = 0; j < m; ++j) {
                long long t = f * rc[j] % MOD;
                long long v = ri[j] - t;
                if (v < 0) v += MOD;
                ri[j] = v;
            }
        }
    }

    // Buffered output of the right half.
    string out;
    out.reserve((size_t)n * n * 11 + 16);
    char buf[16];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long v = a[i][n + j];
            int len = 0;
            if (v == 0) {
                buf[len++] = '0';
            } else {
                char tmp[16];
                int tl = 0;
                while (v > 0) {
                    tmp[tl++] = char('0' + (int)(v % 10));
                    v /= 10;
                }
                while (tl > 0) buf[len++] = tmp[--tl];
            }
            if (j) out.push_back(' ');
            out.append(buf, len);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
