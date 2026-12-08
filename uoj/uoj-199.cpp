// UOJ #199  【CTSC2016】萨菲克斯·阿瑞
// 统计长度 n、m 种字符（第 i 种最多出现 c_i 次）的字符串能产生多少种不同的后缀数组。
//
// 本文件是"部分解"，三个精确分支：
//   A. n <= 10                : 全域穷举 n! 个排列 + 贪心可行性判定（真值器本身）
//   B. m == 2 (n <= 500)      : 闭式 sum_{b=1}^{n-1} feas(b,n-b)*(C(n,b)-1) + 1
//   C. m >= n 且所有 c_i >= n : n!（无约束，所有排列可实现）
// 其余情形（n > 10 且 m >= 3 且存在 c_i < n）本文件不声称能解 -> abort()，
// 绝不输出错误答案。（详见 uoj-199.md）
//
// 编译： g++ -O2 -std=c++14 -Wall -Wextra -o uoj-199 uoj-199.cpp
// 只有 main 读 stdin，无全局构造副作用，无 pthread。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

typedef long long ll;
static const ll MOD = 1000000007LL;

static int n, m;
static ll c[512];

/* ------------------------------------------------------------------ */
/* 可行性判定：给定排列 p（1..n，p[t] 是后缀数组第 t 项）
   1) rk[x] = p 中 x 的下标；rk[n+1] = 0（空后缀最小）。
   2) 相邻项 i,i+1：若 rk[p[i]+1] > rk[p[i+1]+1] 则两者字符必须严格变大（强制块边界）；
      否则可等可变大。
   3) 所以块结构 = 相邻比较序列的极大升段。可在升段内部任意切（切点=可选字符边界），
      下降点必须切。于是给定块大小序列后，判定"能否用 m 个容量 c_1..c_m 的字符按序覆盖"：
      贪心：字符 v 从当前 SA 位置 l 出发，最多吃 min(当前块末尾, l+c_v-1)（块内不能跨）。
      因为每步都取最大、且块末尾与 l+c_v-1 都随 l 单调，贪心最优。
   本函数即该贪心。                                                      */
static int prm[16], rk[16];

static bool feas_perm() {
    static int rend[16];           // 每个块的末尾下标(0-based)
    int nr = 0;
    for (int i = 1; i <= n; i++) {
        if (i == n || rk[prm[i] + 1] > rk[prm[i + 1] + 1]) rend[nr++] = i - 1;
    }
    int l = 0, idx = 0, runEnd = rend[0];
    for (int v = 1; v <= m && l < n; v++) {
        ll e = (ll)l + c[v] - 1;
        if (e > (ll)runEnd) e = runEnd;
        if (e < (ll)l - 1) e = (ll)l - 1;
        l = (int)e + 1;
        while (idx < nr && rend[idx] < l) idx++;
        if (idx < nr) runEnd = rend[idx];
    }
    return l >= n;
}

/* 同一贪心，但块大小序列直接给出（供 m==2 分支复用）。 */
static bool feas_runs(const ll *runs, int nr) {
    ll runEnd = runs[0] - 1, l = 0;
    int j = 0;
    for (int v = 1; v <= m && l < n; v++) {
        ll e = l + c[v] - 1;
        if (e > runEnd) e = runEnd;
        if (e < l - 1) e = l - 1;
        l = e + 1;
        while (j < nr && l > runEnd) { j++; if (j < nr) runEnd += runs[j]; }
    }
    return l >= n;
}

static ll fact[1024];
static ll pw(ll a, ll b) { ll r = 1; a %= MOD; while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; } return r; }
static ll inv(ll a) { return pw(a, MOD - 2); }
static ll binom(int nn, int kk) {
    if (kk < 0 || kk > nn) return 0;
    return fact[nn] * inv(fact[kk]) % MOD * inv(fact[nn - kk]) % MOD;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) abort();
    if (n < 1 || n > 500 || m < 1 || m > 500) abort();          // 超出题面限制
    for (int i = 1; i <= m; i++) {
        if (scanf("%lld", &c[i]) != 1) abort();
        if (c[i] < 0 || c[i] > n) abort();                       // 超出题面限制
    }

    fact[0] = 1;
    for (int i = 1; i <= n + 1; i++) fact[i] = fact[i - 1] * i % MOD;

    /* ---- A. n <= 10：全域穷举（真值器本身，最强形态） ---- */
    if (n <= 10) {
        for (int i = 1; i <= n; i++) prm[i] = i;
        ll cnt = 0;
        do {
            for (int i = 1; i <= n; i++) rk[prm[i]] = i;
            rk[n + 1] = 0;
            if (feas_perm()) cnt++;
        } while (std::next_permutation(prm + 1, prm + n + 1));
        printf("%lld\n", cnt % MOD);
        return 0;
    }

    /* ---- B. m == 2：块数 <= 2，count((n)) = 1，count((b,n-b)) = C(n,b)-1 ---- */
    if (m == 2) {
        ll ans = 0;
        ll one[1] = {(ll)n};
        if (feas_runs(one, 1)) ans = (ans + 1) % MOD;            // 单块：后缀数组唯一(逆序)
        for (int b = 1; b < n; b++) {
            ll runs[2] = {(ll)b, (ll)(n - b)};
            if (feas_runs(runs, 2)) ans = (ans + (binom(n, b) - 1 + MOD) % MOD) % MOD;
        }
        printf("%lld\n", ans % MOD);
        return 0;
    }

    /* ---- C. 无约束：m >= n 且每个 c_i >= n ---- */
    {
        bool unlim = (m >= n);
        for (int i = 1; i <= m; i++) if (c[i] < n) unlim = false;
        if (unlim) { printf("%lld\n", fact[n]); return 0; }
    }

    /* ---- 未覆盖区：宁可 abort，也不输出错误答案 ---- */
    fprintf(stderr, "uoj-199: unsupported input (n=%d m=%d)\n", n, m);
    abort();
}
