// LOJ-6433 「PKUSC2018」最大前缀和
// 题意：n 个数 a[1..n]，求「随机打乱后序列的最大前缀和」的期望 × n!，即所有 n! 个排列的
//       最大前缀和之和 mod 998244353（n ≤ 20）。
// 做法：按「第一次取到最大前缀和的位置 k」分解。令 S 为前 k 个元素：
//   ① S 的排列满足所有真前缀和 < sum(S)；
//   ② 补集的排列满足所有前缀和 ≤ 0（这样后面前缀和不会超过 sum(S)）。
//   把 ① 的排列整体反转 ⇒ 所有真前缀和 > 0，记 h'（「真前缀」全正）。
//   g[mask] = 所有前缀和 ≤ 0 的排列数,  h[mask] = 所有前缀和 > 0 的排列数：
//       g[mask] = [sum(mask) ≤ 0] * Σ_{x} g[mask\{x}]
//       h[mask] = [sum(mask) > 0] * Σ_{x} h[mask\{x}]
//       h'[mask] = Σ_{x} h[mask\{x}]      （去掉最后一个元素后其全部前缀仍需 > 0）
//   答案 = Σ_{mask≠0} sum(mask) * h'[mask] * g[full ^ mask]。
#include <cstdio>
typedef long long ll;
typedef unsigned int u32;

static const int MAXM = 1 << 20;
static const u32 MOD = 998244353u;

static int a[20];
static ll sum[MAXM];
static u32 g[MAXM], h[MAXM];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    int full = (1 << n) - 1;
    g[0] = 1; h[0] = 1; sum[0] = 0;
    for (int mask = 1; mask <= full; mask++) {
        int low = mask & (-mask);
        int idx = __builtin_ctz((unsigned)low);
        sum[mask] = sum[mask ^ low] + a[idx];
        u32 sg = 0, sh = 0;
        int m = mask;
        while (m) {
            int b = m & (-m);
            sg += g[mask ^ b];
            if (sg >= MOD) sg -= MOD;
            sh += h[mask ^ b];
            if (sh >= MOD) sh -= MOD;
            m ^= b;
        }
        g[mask] = (sum[mask] <= 0) ? sg : 0u;
        h[mask] = (sum[mask] > 0) ? sh : 0u;
    }
    u32 ans = 0;
    for (int mask = 1; mask <= full; mask++) {
        u32 f = 0;
        int m = mask;
        while (m) {
            int b = m & (-m);
            f += h[mask ^ b];
            if (f >= MOD) f -= MOD;
            m ^= b;
        }
        ll s = sum[mask] % (ll)MOD;
        if (s < 0) s += MOD;
        unsigned long long term = (unsigned long long)(s % (ll)MOD) * f % MOD;
        term = term * g[full ^ mask] % MOD;
        u32 add = (u32)term;
        ans += add;
        if (ans >= MOD) ans -= MOD;
    }
    printf("%u\n", ans);
    return 0;
}
