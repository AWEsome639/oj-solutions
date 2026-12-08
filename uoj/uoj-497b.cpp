// UOJ #497 新年的复读机 — O(n log A) 版（长度受控的格子 DP）
//
// 模型（上一轮全域穷举验证，本轮原样保留）：
//   总代价 = sum(a) + sum(非根内部区间的 gcd)，最优树 = 嵌套区间链
//   ⇒ ans = sum(a) + g*(n-2) + excess
//     excess = min{ dp(l,r) : gcd(l,r) == g }   （g = 全数组 gcd）
//     dp(l,r) = (gcd(l,r) - g) + min(dp(l+1,r), dp(l,r-1)),   dp(i,i) = 0
//
// 本轮新增的关键约束（把 O(n^2) 压成 O(n log A)）：
//   设 W 是 gcd 首次降到 g 的极小窗口（删任一元素 gcd 都 > g）。
//   对每个 e in W 取素数 p_e | gcd(W\{e})，则 p_e 两两不同且 p_e ∤ a_e，
//   故 a_f >= g * prod_{e != f} p_e >= prod(前 |W|-1 个素数)。
//   由 a_i <= 1e12 得 |W|-1 <= 11（前 11 个素数之积 2.0e11 <= 1e12，前 12 个 7.4e12 > 1e12）
//   ⇒ |W| <= 12。所以只需要长度 <= 12 的格子。
//   实现取 K = 14（余量 2 层）；并且**不是静默截断**：若跑到第 14 层还没有 gcd==g 的格子
//   （即定理前提被打破），循环继续往更长层跑，直到找到为止 —— 只慢，不会错。
//
// 复杂度：O(n * K * log A) 时间（K = 14），O(n) 内存（按长度滚动两层）。
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 200000;
static const int K0 = 14;            // |W| <= 12 已证，取 14 留余量

static ll a[MAXN + 2];
static ll gA[MAXN + 2], gB[MAXN + 2];   // 上一层 / 本层的 gcd(l, r)
static ll dA[MAXN + 2], dB[MAXN + 2];   // 上一层 / 本层的 dp(l, r)

static inline ll gcdll(ll x, ll y) {
    while (y) { ll t = x % y; x = y; y = t; }
    return x;
}

// ---------- 快速输入（只读 stdin，无截断：读不满就 abort） ----------
static char ibuf[1 << 22];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen == 0) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static bool readll(ll &out) {
    int c = gc();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    if (c < '0' || c > '9') return false;
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

int main() {
    ll nn;
    if (!readll(nn)) abort();
    if (nn < 1 || nn > MAXN) abort();
    int n = (int)nn;
    for (int i = 0; i < n; i++) {
        if (!readll(a[i])) abort();
        if (a[i] < 1 || a[i] > 1000000000000LL) abort();   // 1 <= a_i <= 1e12
    }
    if (n == 1) { printf("0\n"); return 0; }               // 已只剩一个数，0 次操作

    ll sum = 0, g = a[0];
    for (int i = 0; i < n; i++) { sum += a[i]; if (i) g = gcdll(g, a[i]); }

    // 长度 1 的层：gcd = a_i，dp = 0
    for (int i = 0; i < n; i++) { gA[i] = a[i]; dA[i] = 0; }

    ll *gp = gA, *gc2 = gB, *dp = dA, *dc = dB;
    ll best = -1;
    for (int len = 2; len <= n; len++) {
        int m = n - len + 1;
        for (int l = 0; l < m; l++) {
            int r = l + len - 1;
            ll G = gcdll(gp[l], a[r]);          // gcd(l,r) = gcd(gcd(l,r-1), a[r])
            gc2[l] = G;
            ll d = (G - g) + std::min(dp[l], dp[l + 1]);
            dc[l] = d;
            if (G == g && (best < 0 || d < best)) best = d;
        }
        ll *t = gp; gp = gc2; gc2 = t;
        t = dp; dp = dc; dc = t;
        // 定理保证 |W| <= 12：跑到 K0 层且已找到即停；否则继续（只慢，不错）
        if (len >= K0 && best >= 0) break;
        if (best == 0) break;                    // dp >= 0，0 已最优
    }
    if (best < 0) abort();                       // 不可能：len = n 时全数组 gcd 必 == g

    printf("%lld\n", sum + g * (ll)(n - 2) + best);
    return 0;
}
