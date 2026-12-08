/* UOJ #629 【统一省选2021 A/B卷】滚榜
 * n<=13, m<=500, a_i<=1e4, 1s / 512MB, 无取模 (答案 <= 13!)
 *
 * 记公布顺序 p_1..p_n, b 沿 p 不降, 总和 m, t_i=a_i+b_i。
 * 归纳可得充要条件:
 *   (A) k>=2: (t_{p_k},-p_k) >lex (t_{p_{k-1}},-p_{k-1})   (刚公布者压过上一名)
 *   (B) k=1 : (t_{p_1},-p_1) >lex (a_j,-j) 对所有 j!=p_1
 * 于是最终排名 = p 的逆序, 排名与公布顺序一一对应。
 * 贪心取每个 b 的最小值即最优(各 d_k 单调依赖 d_{k-1});
 * 多出来的题数全部加在最后公布(=最终第一)的队伍上, 不破坏任何约束
 * => 某个排名合法 <=> 最小总和 <= m。
 *   d_1 = max(0, max_{j!=p_1}a_j - a_{p_1}) (+1 若并列且 p_1 编号更大)
 *   d_k = d_{k-1} + max(0, a_{p_{k-1}}-a_{p_k}) + [并列且 p_k>p_{k-1}]
 *   sum = n*d_1 + Σ_{j=2..n} (n-j+1)*(d_j-d_{j-1})
 * 子集 DP: (mask, 最后公布的队伍, 已累计最小和) 计数。
 */
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static int n, m;
static int a[13];

static const int MAXLAYER = 1716; /* max C(13,k) */
static long long bufA[MAXLAYER * 13 * 501];
static long long bufB[MAXLAYER * 13 * 501];

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i)
        if (scanf("%d", &a[i]) != 1) return 0;

    int full = (1 << n) - 1;
    int W = m + 1;
    int stride = n * W;

    /* 公布第一名的 b 下界 */
    static long long base[13];
    for (int i = 0; i < n; ++i) {
        int mxs = -1, argmin = -1;
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;
            if (a[j] > mxs) { mxs = a[j]; argmin = j; }
        }
        long long d = (mxs > a[i]) ? (long long)(mxs - a[i]) : 0;
        if (argmin >= 0 && a[i] + d == mxs && !(i < argmin)) ++d;
        base[i] = d;
    }

    /* 相邻两步所需的最小增量 */
    static int inc[13][13];
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v) {
            int d = a[u] - a[v];
            if (d < 0) d = 0;
            if (a[u] >= a[v] && v > u) ++d;
            inc[u][v] = d;
        }

    static vector<int> layer[14];
    for (int mask = 0; mask <= full; ++mask)
        layer[__builtin_popcount((unsigned)mask)].push_back(mask);
    static int rankOf[8192];
    for (int k = 0; k <= n; ++k)
        for (int r = 0; r < (int)layer[k].size(); ++r) rankOf[layer[k][r]] = r;

    long long *cur = bufA, *nxt = bufB;
    for (int i = 0; i < n; ++i) {
        long long c = base[i] * (long long)n;
        if (c <= m)
            cur[rankOf[1 << i] * stride + i * W + (int)c] += 1;
    }

    for (int k = 1; k < n; ++k) {
        int w = n - k;
        int sz = (int)layer[k + 1].size() * stride;
        for (int t = 0; t < sz; ++t) nxt[t] = 0;
        const vector<int> &L = layer[k];
        for (size_t ri = 0; ri < L.size(); ++ri) {
            int mask = L[ri];
            int rbase = (int)ri * stride;
            for (int last = 0; last < n; ++last) {
                if (!((mask >> last) & 1)) continue;
                const long long *row = cur + rbase + last * W;
                for (int c = 0; c <= m; ++c) {
                    long long val = row[c];
                    if (!val) continue;
                    for (int v = 0; v < n; ++v) {
                        if ((mask >> v) & 1) continue;
                        int nc = c + w * inc[last][v];
                        if (nc <= m)
                            nxt[rankOf[mask | (1 << v)] * stride + v * W + nc] += val;
                    }
                }
            }
        }
        swap(cur, nxt);
    }

    long long ans = 0;
    for (int last = 0; last < n; ++last)
        for (int c = 0; c <= m; ++c)
            ans += cur[last * W + c]; /* 满集在 layer[n] 里的 rank 为 0 */
    printf("%lld\n", ans);
    return 0;
}
