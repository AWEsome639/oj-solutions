#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int G = 3;
static const int MAXN = 1 << 21;

int fa[MAXN + 16];
int fb[MAXN + 16];
int roots[MAXN];
int iroots[MAXN];
char sa[1000005];
char sb[1000005];
char outbuf[1 << 16];

int mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

// Forward NTT in DIF order: natural input, bit-reversed output.
void ntt_forward(int *a, int n, const int *rt) {
    for (int len = n; len > 1; len >>= 1) {
        int half = len >> 1;
        int step = n / len;
        for (int i = 0; i < n; i += len) {
            int *p = a + i;
            int ridx = 0;
            for (int j = 0; j < half; ++j) {
                int u = p[j];
                int v = p[j + half];
                int s = u + v;
                if (s >= MOD) s -= MOD;
                int d = u - v;
                if (d < 0) d += MOD;
                p[j] = s;
                p[j + half] = (long long)d * rt[ridx] % MOD;
                ridx += step;
            }
        }
    }
}

// Inverse NTT in DIT order: bit-reversed input, natural output.
void ntt_inverse(int *a, int n, const int *irt) {
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        int step = n / len;
        for (int i = 0; i < n; i += len) {
            int *p = a + i;
            int ridx = 0;
            for (int j = 0; j < half; ++j) {
                int u = p[j];
                int v = (long long)p[j + half] * irt[ridx] % MOD;
                int s = u + v;
                if (s >= MOD) s -= MOD;
                int d = u - v;
                if (d < 0) d += MOD;
                p[j] = s;
                p[j + half] = d;
                ridx += step;
            }
        }
    }
    int inv_n = mod_pow(n, MOD - 2);
    for (int i = 0; i < n; ++i) {
        a[i] = (long long)a[i] * inv_n % MOD;
    }
}

int main() {
    if (scanf("%s", sa) != 1) return 0;
    if (scanf("%s", sb) != 1) return 0;

    int la = (int)strlen(sa);
    int lb = (int)strlen(sb);

    int need = la + lb - 1;
    int n = 1;
    while (n < need) n <<= 1;

    for (int i = 0; i < la; ++i) fa[i] = sa[la - 1 - i] - '0';
    for (int i = 0; i < lb; ++i) fb[i] = sb[lb - 1 - i] - '0';
    memset(fa + la, 0, (n - la) * sizeof(int));
    memset(fb + lb, 0, (n - lb) * sizeof(int));

    int base = mod_pow(G, (MOD - 1) / n);
    roots[0] = 1;
    for (int i = 1; i < n; ++i) {
        roots[i] = (long long)roots[i - 1] * base % MOD;
    }
    int inv_base = mod_pow(base, MOD - 2);
    iroots[0] = 1;
    for (int i = 1; i < n; ++i) {
        iroots[i] = (long long)iroots[i - 1] * inv_base % MOD;
    }

    ntt_forward(fa, n, roots);
    ntt_forward(fb, n, roots);
    for (int i = 0; i < n; ++i) {
        fa[i] = (long long)fa[i] * fb[i] % MOD;
    }
    ntt_inverse(fa, n, iroots);

    // Every convolution coefficient is below MOD:
    // at most 1000001 terms, each term at most 81.
    int carry = 0;
    for (int i = 0; i < n; ++i) {
        int cur = fa[i] + carry;
        fa[i] = cur % 10;
        carry = cur / 10;
    }
    int total = n;
    while (carry > 0) {
        fa[total++] = carry % 10;
        carry /= 10;
    }

    while (total > 1 && fa[total - 1] == 0) --total;

    int pos = 0;
    for (int i = total - 1; i >= 0; --i) {
        outbuf[pos++] = (char)('0' + fa[i]);
        if (pos == (int)sizeof(outbuf)) {
            fwrite(outbuf, 1, pos, stdout);
            pos = 0;
        }
    }
    outbuf[pos++] = '\n';
    fwrite(outbuf, 1, pos, stdout);
    return 0;
}
