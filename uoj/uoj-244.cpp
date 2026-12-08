// UOJ #244. 【UER #7】短路
// 标准 IO（附件只有 ex_short*.in/out，没有 grader.cpp / *.h）=> 必须有 main
//
// 建模：主板是 (2n+1)x(2n+1) 网格，中继器 (i,j) 的延时 = a_{max(|i-n-1|,|j-n-1|)}，
// 即由到中心 (n+1,n+1) 的切比雪夫距离 d 决定"层号"，第 d 层是一个环，层 0 是中心单点。
// 导线可无限加、每根只连相邻两个中继器（4 邻接）=> 可走图就是整张网格图，
// 问题 = 点权最短路（起点 (1,1) 与终点 (2n+1,2n+1) 的权都要算）。
//
// 结论：
//   最优路径 = 从外层的角沿对角"下潜"到第 k 层，沿第 k 层的环走半圈
//   （角 → 对角对角，4k+1 个点），再对称地升回第 n 层。于是
//     ans = min_{0<=k<=n} ( 2*D(k) + (4k+1)*a_k )
//   D(k) = 从第 n 层角下潜到第 k 层角的点权和 = SUF(k+1) + G(n-k)
//     SUF(i) = a_i + ... + a_n
//     G(m)   = sum_{j=1..m} P_j,  P_j = min(a_n, a_{n-1}, ..., a_{n-j+1})（最外侧 j 层的最小值）
//   D(k) 的由来：下潜恰好用 2(n-k) 个点；第 j 层用 c_j 个点，须 c_j>=1 且每个"外层后缀"
//   之和不小于其长度的 2 倍。等价于把 n-k 个额外点放进外层，每个额外点独立地取
//   它能到达的最外层的最小值 => 求和即为 G(m)。
#include <cstdio>

typedef long long ll;

const int MAXN = 100005;

static int n;
static ll a[MAXN];
static ll suf[MAXN + 2];   // suf[i] = a[i] + ... + a[n]
static ll prefmin[MAXN];   // prefmin[j] = min(a[n], ..., a[n-j+1])，j = 1..n

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i <= n; ++i) {
        if (scanf("%lld", &a[i]) != 1) return 0;
    }

    suf[n + 1] = 0;
    for (int i = n; i >= 0; --i) suf[i] = suf[i + 1] + a[i];

    for (int j = 1; j <= n; ++j) {
        ll prev = (j == 1) ? a[n] : prefmin[j - 1];
        prefmin[j] = (a[n - j + 1] < prev) ? a[n - j + 1] : prev;
    }

    // k 从 n 递减到 0 时 m = n-k 递增，G 单调累加，整体 O(n)
    ll G = 0, ans = -1;
    int m = 0;
    for (int k = n; k >= 0; --k) {
        while (m < n - k) {
            ++m;
            G += prefmin[m];
        }
        ll cur = 2 * G + 2 * suf[k + 1] + (4LL * k + 1) * a[k];
        if (ans < 0 || cur < ans) ans = cur;
    }

    printf("%lld\n", ans);
    return 0;
}
