#include <cstdio>

using namespace std;

// LOJ #10179 「一本通 5.5 例 5」Banknotes  (原题 POI 2005)
//
// 题意: n 种面值 b[i]，第 i 种最多用 c[i] 枚，求恰好凑出面值 k 的最少硬币数。
// 这是"带数量限制的多重背包求最小值"(不是方案计数)，朴素做法 O(n*k*c) 会超时。
//
// 单调队列(余数分组)优化: 对某种面值 b、数量 c，把 j 按 mod b 分成 b 组，
// 组内 j = r + t*b。
//   new[r+t*b] = min_{s in [t-c, t]} ( old[r+s*b] + (t-s) )
//              = t + min_{s in [t-c, t]} ( old[r+s*b] - s )
// 括号内只与 s 有关，窗口长度 c+1 固定 => 每个余数组用单调队列求滑动最小值，
// 总复杂度 O(n*k)。
//
// 数据范围: n <= 200, b[i] <= 2e4, c[i], k <= 2e4，故 O(n*k) = 4e6 步。

static const int MAXN = 205;
static const int MAXK = 20000;
static const int INF = 0x3f3f3f3f;

static int b[MAXN], c[MAXN];
static int dp[MAXK + 5];    // dp[j] = 恰好凑出 j 的最少枚数
static int ndp[MAXK + 5];   // 加入当前面额后的新答案
// 单调队列: 存组内下标 s 及其键值 old[r+s*b] - s
static int qs[MAXK + 5], qv[MAXK + 5];

static int readInt() {
    int x = 0, sg = 1, ch = getchar();
    while (ch != '-' && (ch < '0' || ch > '9')) {
        if (ch == EOF) return 0;
        ch = getchar();
    }
    if (ch == '-') { sg = -1; ch = getchar(); }
    while (ch >= '0' && ch <= '9') { x = x * 10 + (ch - '0'); ch = getchar(); }
    return x * sg;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    for (int i = 0; i < n; ++i) b[i] = readInt();
    for (int i = 0; i < n; ++i) c[i] = readInt();
    int k = readInt();

    for (int j = 0; j <= k; ++j) dp[j] = INF;
    dp[0] = 0;

    for (int i = 0; i < n; ++i) {
        int bb = b[i], cc = c[i];
        for (int j = 0; j <= k; ++j) ndp[j] = dp[j];   // 一枚都不用
        if (bb <= k) {
            for (int r = 0; r < bb; ++r) {              // 按余数分组
                int head = 0, tail = 0;
                for (int t = 0, j = r; j <= k; ++t, j += bb) {
                    // 窗口左端滑出: s < t - c 的候选作废
                    while (head < tail && qs[head] < t - cc) ++head;
                    // 插入 s = t (即"当前面额用 0 枚"这一项)
                    if (dp[j] < INF) {
                        int key = dp[j] - t;
                        while (head < tail && qv[tail - 1] >= key) --tail;
                        qs[tail] = t; qv[tail] = key; ++tail;
                    }
                    if (head < tail) {
                        int val = qv[head] + t;
                        if (val < ndp[j]) ndp[j] = val;
                    }
                }
            }
        }
        for (int j = 0; j <= k; ++j) dp[j] = ndp[j];
    }

    // 原题保证 k 可被凑出；为稳妥起见，不可达时按惯例输出 -1。
    if (dp[k] >= INF) puts("-1");
    else printf("%d\n", dp[k]);
    return 0;
}
