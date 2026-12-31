#include <cstdio>
#include <vector>
using namespace std;
static const long long MOD = 1000000007LL;
static const int MAXV = 1000002;
static int cnt[MAXV + 2];
static long long hv[MAXV + 2];
static long long pw2[MAXV + 2];

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    int maxV = 0;
    for (int i = 0; i < N; i++) {
        int a;
        if (scanf("%d", &a) != 1) break;
        if (a > MAXV) a = MAXV;
        cnt[a]++;
        if (a > maxV) maxV = a;
    }
    pw2[0] = 1;
    for (int i = 1; i <= maxV; i++) pw2[i] = (pw2[i - 1] * 2) % MOD;
    long long ans = 0;
    /* ratio 1: subsets of equal values, size >= 2 */
    for (int v = 1; v <= maxV; v++) {
        int c = cnt[v];
        if (c >= 2) {
            long long val = (pw2[c] - 1 - c) % MOD;
            if (val < 0) val += MOD;
            ans = (ans + val) % MOD;
        }
    }
    /* ratio r >= 2, values strictly increasing */
    for (int r = 2; r <= maxV; r++) {
        int lim = maxV / r;
        for (int v = lim; v >= 1; v--) {
            if (cnt[v] == 0) { hv[v] = 0; continue; }
            int u = v * r;
            long long sub;
            if (u > maxV) sub = 0;
            else if (u > lim) sub = cnt[u];          /* length-1 chains at u only */
            else sub = hv[u];
            hv[v] = (long long)cnt[v] * ((sub + 1) % MOD) % MOD;
        }
        for (int v = 1; v <= lim; v++) {
            if (cnt[v] == 0) continue;
            int u = v * r;
            long long sub = (u > lim) ? cnt[u] : hv[u];
            ans = (ans + (long long)cnt[v] * sub) % MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
