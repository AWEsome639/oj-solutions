// UOJ #497 新年的复读机 — 第 3 轮：**正确性修复版（但不是 100 分解）**
//
// 第 3 轮结论（详见 uoj-497c.md）：
//   上一版 uoj-497b.cpp 的「只算长度 <= 14 层」是**错的**，且不是差一层，是整条假设错：
//     excess = min{ dp(l,r) : gcd(l,r) == g }  在数学上恒等于 dp(0,n-1)（整个数组那一格），
//     而**取到最小值的 gcd==g 格子可以长达 O(n)**（反例 n=27 时最优格长 17，n=45 时 37）。
//   「|W| <= 12」只约束**极小窗口**，不约束 dp 的最小值位置 —— 延长一个 gcd==g 区间
//   只会让 dp 更小或不变（dp(C) <= dp(任何 C 内的极小窗口)），所以上界方向反了。
//   ⇒ 层截断只会让 excess **偏大**（取的是子集的最小值），表现为 WA，永远不是 TLE。
//
// 本文件 = 唯一已被证正确的算法：**全层 O(n^2) 链 DP**（即上一轮的 uoj-497.cpp 语义），
//   只在本轮把注释改成正确的结论，代码逻辑与 uoj-497.cpp 一致（不改它，另存本文件）。
//   ⚠️ 性能：最坏形态 n=2e5 约 192 s > 2 s ⇒ **只能拿子任务 1~3（35 分）**。
//   ⚠️ 按「拿不到 100 只交 .md」的纪律：**本 cpp 不作为提交解**，只留作正确性基线。
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 200000;

static ll a[MAXN + 2];
static ll gA[MAXN + 2], gB[MAXN + 2];   // 上一层 / 本层的 gcd(l, r)
static ll dA[MAXN + 2], dB[MAXN + 2];   // 上一层 / 本层的 dp(l, r)

static inline ll gcdll(ll x, ll y) {
    while (y) { ll t = x % y; x = y; y = t; }
    return x;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) abort();
    if (n < 1 || n > MAXN) abort();
    for (int i = 0; i < n; i++) {
        if (scanf("%lld", &a[i]) != 1) abort();
        if (a[i] < 1 || a[i] > 1000000000000LL) abort();   // 1 <= a_i <= 1e12
    }
    if (n == 1) { printf("0\n"); return 0; }               // 已只剩一个数，0 次操作

    ll sum = 0, g = a[0];
    for (int i = 0; i < n; i++) { sum += a[i]; if (i) g = gcdll(g, a[i]); }

    // 快路径：某对相邻数 gcd 就等于 g ⇒ excess = 0（起手即到 g），答案 = sum + g*(n-2)
    for (int i = 0; i + 1 < n; i++) {
        if (gcdll(a[i], a[i + 1]) == g) {
            printf("%lld\n", sum + g * (ll)(n - 2));
            return 0;
        }
    }

    ll *gp = gA, *gc = gB, *dp = dA, *dc = dB;
    for (int i = 0; i < n; i++) { gp[i] = a[i]; dp[i] = 0; }   // 长度 1 的层

    // 全层 DP：必须跑到 len = n。excess = min over gcd==g cells，其最小值由 len=n 的整数组格取到。
    ll best = -1;
    for (int L = 2; L <= n; L++) {
        int m = n - L + 1;
        for (int l = 0; l < m; l++) {
            int r = l + L - 1;
            ll G = gcdll(gp[l], a[r]);          // gcd(l,r) = gcd(gcd(l,r-1), a[r])
            gc[l] = G;
            ll d = (G - g) + std::min(dp[l], dp[l + 1]);
            dc[l] = d;
            if (G == g && (best < 0 || d < best)) best = d;
        }
        ll *t = gp; gp = gc; gc = t;
        t = dp; dp = dc; dc = t;
    }
    if (best < 0) abort();
    printf("%lld\n", sum + g * (ll)(n - 2) + best);
    return 0;
}
