// UOJ #311. 【UNR #2】积劳成疾
// 求 sum over all a in [1..n]^n of prod_{windows of length k} w_{max(window)} mod 998244353
//
// DP: G(i,m) = weighted sum over arrays of length i with values in [1,m]
//   (weights only from windows fully inside this block)
// Recurrence: let t = first position of the block's maximum M (<= m)
//   G(i,m) = G(i,m-1) + sum_{t=1..i} G(t-1,m-1) * G(i-t,m) * w_M^{c(t)}
//   where c(t) = #windows of length k inside [1,i] containing t.
// Answer = G(n,n). Complexity O(n^3).
#include <cstdio>
#include <algorithm>

const int MAXN = 405;
const long long MOD = 998244353LL;

static int w[MAXN];
static long long prevG[MAXN], curG[MAXN], pw[MAXN];

int main(void) {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &w[i]);

    // m = 0: G(0,0)=1, G(i,0)=0 for i>=1
    prevG[0] = 1;
    for (int i = 1; i <= n; ++i) prevG[i] = 0;

    for (int m = 1; m <= n; ++m) {
        pw[0] = 1;
        for (int c = 1; c <= k; ++c) pw[c] = pw[c - 1] * (long long)w[m] % MOD;

        curG[0] = 1;
        for (int i = 1; i <= n; ++i) {
            long long s = prevG[i]; // the G(i,m-1) part
            for (int t = 1; t <= i; ++t) {
                // number of length-k windows inside [1,i] that contain t
                int lo = std::min(i - k + 1, t);
                int hi = std::max(1, t - k + 1);
                int c = lo - hi + 1;
                if (c < 0) c = 0;
                long long term = prevG[t - 1] * curG[i - t] % MOD * pw[c] % MOD;
                s += term;
                if (s >= (long long)MOD * MOD) s %= MOD;
            }
            curG[i] = s % MOD;
        }
        for (int i = 0; i <= n; ++i) prevG[i] = curG[i];
    }

    printf("%lld\n", prevG[n] % MOD);
    return 0;
}
