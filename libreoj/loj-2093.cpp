// LOJ 2093 「ZJOI2016」线段树
// 01 principle：把每个位置的最终值拆成 Σ_v [final_i > v]，对每个阈值 v 把序列变成 01 序列
// （1 = 该位置的值 > v），则答案 = max_a * T^q - Σ_v (Δv) * (#方案使 final_i ≤ v)。
// 对固定的 01 序列：每个极长 0 段（被两端的 1 夹住，边界外视为 1）互相独立。
// dp[l][r] = 经过若干次操作后，某段 0 的左右边界恰为 l, r 的方案数，
//   转移：dp'[l][r] = dp[l][r]*f(l,r) + Σ_{l'<l} l'*dp[l'][r] + Σ_{r'>r} (n-r'+1)*dp[l][r']
//   f(l,r) = 完全落在 [1,l] / [r,n] / (l,r) 内的区间个数（这些区间不会改变该段）。
// "整体 dp"：所有阈值共用同一套转移，只有初值不同，于是把各阈值的初值加权叠加后只跑一遍 dp。
// 复杂度 O(n^2 q + n^2)。
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static const int M = 405;
int n, q;
int a[M], ord_[M], one_[M];
int dp[M][M];
int s1buf[2][M];
int *s1_prev = s1buf[0], *s1_cur = s1buf[1];
int fl[M][M];
long long ansv[M];

static long long qpow(long long b, long long e) {
    long long r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; i++) { scanf("%d", &a[i]); ord_[i] = i; }
    sort(ord_ + 1, ord_ + 1 + n, [](int x, int y) { return a[x] < a[y]; });

    // 初值：按阈值从大到小加入 1，相邻 1 之间的段 (l,r) 累加区间权值 a[p_i]-a[p_{i-1}]
    one_[n + 1] = 1;
    for (int i = n; i >= 1; i--) {
        int ls = 0;
        one_[ord_[i]] = 1;
        int w = a[ord_[i]] - (i >= 2 ? a[ord_[i - 1]] : 0);
        if (w < 0) w += MOD;
        for (int j = 1; j <= n + 1; j++)
            if (one_[j]) {
                int t = dp[ls][j] + w;
                if (t >= MOD) t -= MOD;
                dp[ls][j] = t;
                ls = j;
            }
    }

    // f(l,r)
    for (int l = 0; l <= n; l++)
        for (int r = l + 2; r <= n + 1; r++) {
            long long x1 = (long long)(l + 1) * l / 2;
            long long x2 = (long long)(n - r + 1) * (n - r + 2) / 2;
            long long x3 = (long long)(r - l) * (r - l - 1) / 2;
            fl[l][r] = (int)((x1 + x2 + x3) % MOD);
        }

    // 融合 s1/s2 的一趟转移：l 从小到大，每行 r 从大到小维护后缀和
    for (int it = 0; it < q; it++) {
        for (int l = 0; l <= n; l++) {
            int *dpl = dp[l];
            int *s1p = (l ? s1_prev : nullptr);   // s1[l-1][*]
            long long acc = 0;                     // Σ_{r'>r} (n-r'+1)*dp[l][r']
            for (int r = n + 1; r >= l + 2; r--) {
                int old = dpl[r];
                long long pre = (l ? (long long)s1p[r] : 0LL);
                s1_cur[r] = (int)((pre + (long long)l * old) % MOD);
                long long val = (long long)old * fl[l][r] % MOD + pre + acc;
                dpl[r] = (int)(val % MOD);
                acc += (long long)(n - r + 1) * old;
                if (acc >= (long long)MOD * MOD) acc %= MOD;
            }
            int *tmp = s1_prev; s1_prev = s1_cur; s1_cur = tmp;
        }
    }

    long long T = (long long)n * (n + 1) / 2 % MOD;
    long long base = (long long)(a[ord_[n]] % MOD) * qpow(T, q) % MOD;
    for (int i = 1; i <= n; i++) ansv[i] = base;

    for (int l = 0; l <= n; l++) {
        long long acc = 0;
        for (int r = n + 1; r >= l + 2; r--) {
            acc += dp[l][r];
            if (acc >= MOD) acc -= MOD;
            int i = r - 1;
            if (i >= 1 && i <= n) ansv[i] -= acc;
        }
    }
    for (int i = 1; i <= n; i++) {
        long long v = ansv[i] % MOD;
        if (v < 0) v += MOD;
        printf("%lld%c", v, i == n ? '\n' : ' ');
    }
    return 0;
}
