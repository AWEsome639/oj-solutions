#include <bits/stdc++.h>
using namespace std;

const int N = 2010, MOD = 1000000007;

int jc[N * 3], fjc[N * 3];

inline void mod(int &x) { if (x >= MOD) x -= MOD; if (x < 0) x += MOD; }
inline int qm(int x, int y = MOD - 2) {
    int res = 1;
    for (; y; y >>= 1, x = 1LL * x * x % MOD)
        if (y & 1) res = 1LL * res * x % MOD;
    return res;
}
inline int C(int n, int m) {
    return m > n || n < 0 || m < 0 ? 0 : 1LL * jc[n] * fjc[m] % MOD * fjc[n - m] % MOD;
}
inline int P(int n, int m) {
    return m > n || n < 0 || m < 0 ? 0 : 1LL * jc[n] * fjc[n - m] % MOD;
}

int n, all = 0, f[N * 3][2], g[N * 3][2], ans = 1, cnt = 0;
char s[3][N];

inline int chk() {
    if (s[0][1] == 'x' || s[2][1] == 'x' || s[0][n] == 'x' || s[2][n] == 'x') return 0;
    for (int i = 1; i < n; ++i) {
        if (s[0][i] == 'x' && s[0][i + 1] == 'x') return 0;
        if (s[2][i] == 'x' && s[2][i + 1] == 'x') return 0;
    }
    return 1;
}

void init(int i) {
    all = (s[0][i] == 'x') + (s[2][i] == 'x') + 1;
    for (int j = 1; j <= all; ++j) f[j][0] = f[j][1] = 0;
    f[all][0] = jc[all - 1];
    for (int i = 1; i < all; ++i) f[i][1] = jc[all - 1];
    for (int j = 1; j <= all; ++j) {
        mod(g[j][0] = g[j - 1][0] + f[j][0]);
        mod(g[j][1] = g[j - 1][1] + f[j][1]);
    }
}

void get(int i) {
    int c = (s[0][i] == 'x') + (s[2][i] == 'x');
    all += c + 1;
    for (int j = 1; j <= all; ++j) f[j][0] = f[j][1] = 0;
    for (int j = c + 1; j <= all; ++j) mod(f[j][0] += 1LL * P(j - 1, c) * g[all - c - 1][0] % MOD);
    for (int j = c + 1; j <= all; ++j) mod(f[j][0] += 1LL * P(j - 1, c) * (g[all - c - 1][1] - g[j - c - 1][1]) % MOD);
    for (int x = 0; x < c; ++x)
        for (int j = 1; j <= all - c; ++j)
            mod(f[j + x][1] += 1LL * jc[c] * C(j + x - 1, j - 1) % MOD * C(all - j - x, c - x) % MOD * g[j - 1][0] % MOD);
    for (int j = 1; j <= all; ++j) {
        mod(g[j][0] = g[j - 1][0] + f[j][0]);
        mod(g[j][1] = g[j - 1][1] + f[j][1]);
    }
}

int main() {
    scanf("%d", &n);
    scanf("%s %s %s", s[0] + 1, s[1] + 1, s[2] + 1);
    if (!chk()) { printf("0\n"); return 0; }
    jc[0] = 1;
    for (int i = 1; i <= n * 3; ++i) jc[i] = 1LL * jc[i - 1] * i % MOD;
    fjc[n * 3] = qm(jc[n * 3]);
    for (int i = n * 3 - 1; i >= 0; --i) fjc[i] = 1LL * fjc[i + 1] * (i + 1) % MOD;
    for (int i = 1, j; i <= n; i = j) {
        if (s[1][i] == 'o') {
            cnt += (s[0][i] == 'x') + (s[2][i] == 'x');
            j = i + 1;
        } else {
            for (j = i; j <= n && s[1][j] == s[1][i]; ++j);
            init(i);
            for (int k = i + 1; k < j; ++k) get(k);
            ans = 1LL * (g[all][0] + g[all][1]) % MOD * ans % MOD * fjc[all] % MOD;
            cnt += all;
        }
    }
    ans = 1LL * ans * jc[cnt] % MOD;
    printf("%d\n", ans);
    return 0;
}
// Time: O(N^2), Memory: O(N)
