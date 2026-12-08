// UOJ #497 新年的复读机
// 模型（已穷举验证）：
//   一次合并 x,y -> gcd(x,y) 花 x+y，总花费 = 合并树上每个非根结点的值之和
//   = sum(a) + sum(每个非根内部区间的 gcd)。
//   最优树一定是"链式"（梳状）：存在嵌套区间链 I_2 ⊂ I_3 ⊂ ... ⊂ I_L，
//   |I_k| = k，每步只向左右扩一格；L = 第一次 gcd 变成全数组 gcd 的规模。
//   于是  ans = sum(a) + g*(n-2) + min over paths of sum_{k=2..L}(gcd(I_k) - g)
//   其中最后一项记为 excess，dp(l,r) = (gcd(l,r)-g) + min(dp(l+1,r), dp(l,r-1))，
//   边长 1 的格 dp = 0，excess = min{ dp(l,r) : gcd(l,r) = g }。
// 复杂度：O(n^2) 时间 / O(n) 内存（按区间长度滚动）。
// 能力边界：n <= 3000 稳过（子任务 1~3，35 分）；n = 2e5 需未完成的快速解。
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
    if (n == 1) { printf("0\n"); return 0; }               // 已经只剩一个数

    ll sum = 0, g = a[0];
    for (int i = 0; i < n; i++) { sum += a[i]; if (i) g = gcdll(g, a[i]); }

    // 若某对相邻数 gcd 就等于 g，则 excess = 0（起手即到 g）
    for (int i = 0; i + 1 < n; i++) {
        if (gcdll(a[i], a[i + 1]) == g) {
            printf("%lld\n", sum + g * (ll)(n - 2));
            return 0;
        }
    }

    ll *gp = gA, *gc = gB, *dp = dA, *dc = dB;
    for (int i = 0; i < n; i++) { gp[i] = a[i]; dp[i] = 0; }   // 长度 1 的层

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
    printf("%lld\n", sum + g * (ll)(n - 2) + best);
    return 0;
}
