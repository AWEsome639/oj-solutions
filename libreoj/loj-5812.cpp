#include <cstdio>
#include <algorithm>
using namespace std;

static const int MOD = 1000000007;
static const int MAXN = 5005;

int n, p;
int a[MAXN];
int pw[MAXN * MAXN + 5];
int preSum[MAXN];
int g[MAXN];
int diagS[MAXN];
int h[MAXN];

inline void addmod(int &x, long long y) {
    x = int((x + y) % MOD);
}

void solve() {
    scanf("%d%d", &n, &p);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    a[n + 1] = 0;

    int maxPow = n * n;
    pw[0] = 1;
    for (int i = 1; i <= maxPow; i++)
        pw[i] = int(1LL * pw[i - 1] * p % MOD);

    preSum[0] = 0;
    for (int i = 1; i <= n; i++) {
        preSum[i] = preSum[i - 1] + pw[i];
        if (preSum[i] >= MOD) preSum[i] -= MOD;
    }

    // g[i]: weighted sum of pair-free sequences of length i with values 1..i.
    g[0] = 1;
    diagS[0] = 0;
    for (int i = 1; i <= n; i++) {
        long long gi = 0, di = 0;
        for (int j = 1; j <= i; j++) {
            long long fj;
            if (j == 1) {
                fj = 1LL * preSum[i] * pw[i - 1] % MOD * g[i - 1] % MOD;
            } else {
                fj = 1LL * diagS[j - 1] * g[i - j] % MOD * pw[(i - j) * j] % MOD;
            }
            gi += fj;
            if (gi >= MOD) gi -= MOD;
            di = (di + fj * preSum[j]) % MOD;
        }
        g[i] = int(gi);
        diagS[i] = int(di);
    }

    // h[i]: weighted sum for prefix ending with a fixed (untouched) wall at i.
    fill(h, h + n + 2, 0);
    h[0] = 1;
    for (int i = 1; i <= n + 1; i++) {
        if (i <= n && a[i] == i) continue;
        long long hi = 0;
        int ai = a[i];
        for (int j = 0; j < i; j++) {
            if (j > 0 && a[j] == j) continue;
            if (j < a[j] && a[j] < i) continue;
            if (j < ai && ai < i) continue;
            long long coef = 1LL * g[i - j - 1] * pw[(i - j - 1) * j] % MOD;
            hi += 1LL * h[j] * coef % MOD * pw[ai] % MOD;
            if (hi >= (1LL << 62)) hi %= MOD;
        }
        h[i] = int(hi % MOD);
    }

    printf("%d\n", h[n + 1]);
}

int main() {
    FILE *fp = fopen("bird.in", "r");
    if (fp) {
        fclose(fp);
        freopen("bird.in", "r", stdin);
        freopen("bird.out", "w", stdout);
    }
    int c, t;
    if (scanf("%d%d", &c, &t) != 2) return 0;
    while (t--) solve();
    return 0;
}
