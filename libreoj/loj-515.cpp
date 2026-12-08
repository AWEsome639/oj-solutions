// LOJ-515 「LibreOJ β Round #2」贪心只能过样例
// 题意：n 个数，x_i ∈ [a_i,b_i]，S = Σ x_i^2，求 S 的不同取值个数。
// n,a_i,b_i ≤ 100  =>  Σb_i^2 ≤ 100*100^2 = 1e6
// 做法：bitset 背包。dp 记录可达的 S；对每个 i：nxt = OR_{k=a..b} (dp << k^2)
#include <cstdio>
#include <cstring>
#include <cstdint>

static const int MAXS = 1000000;          // 最大可能的 S
static const int WMAX  = (MAXS >> 6) + 2; // 需要的 64 位字数

static uint64_t cur[WMAX], nxt[WMAX];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    memset(cur, 0, sizeof(cur));
    cur[0] = 1ULL;              // S = 0 可达
    int lo = 0, hi = 0;         // 当前可达区间 [lo,hi]

    for (int i = 0; i < n; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        int nlo = lo + a * a;
        int nhi = hi + b * b;
        if (nhi > MAXS) nhi = MAXS;
        int topw = nhi >> 6;
        memset(nxt, 0, sizeof(uint64_t) * (size_t)(topw + 2));

        for (int k = a; k <= b; k++) {
            int s = k * k;
            int wq = s >> 6, rb = s & 63;
            int wlo = (lo + s) >> 6;
            int whi = (hi + s) >> 6;
            if (whi > topw) whi = topw;
            if (rb == 0) {
                for (int j = whi; j >= wlo; j--) {
                    int src = j - wq;
                    if (src < 0) continue;
                    uint64_t v = cur[src];
                    if (v) nxt[j] |= v;
                }
            } else {
                for (int j = whi; j >= wlo; j--) {
                    int src = j - wq;
                    if (src < 0) continue;
                    uint64_t v = cur[src] << rb;
                    if (src - 1 >= 0) v |= cur[src - 1] >> (64 - rb);
                    if (v) nxt[j] |= v;
                }
            }
        }
        memcpy(cur, nxt, sizeof(uint64_t) * (size_t)(topw + 2));
        lo = nlo;
        hi = nhi;
    }

    long long ans = 0;
    for (int j = 0; j <= (hi >> 6) && j < WMAX; j++)
        ans += (long long)__builtin_popcountll(cur[j]);
    printf("%lld\n", ans);
    return 0;
}
