// UOJ #96 【集训队互测2015】胡策的小树
//
// 模型（推导见 uoj-96.md）：
//   每只猴子独立走一个 n 状态马氏链：从 i(>1) 以 p_i=a_i/n 上跳到 fa(i)，
//   否则以 1-p_i 等概率落回 subtree(i) 内任意点（含 i）；根 1 恒以概率 1 落回全树均匀。
//   g_t = 该秒成功上跳的猴子数 / n，故 long-run 平均 = Σ_v π(v) p_v。
//
//   对 v != 根做割平衡：π(v)p_v = s_v · Σ_{u 真祖先 of v} π(u)q_u/s_u
//   ⇒ π(v) ∝ s_v·t_v，t_root = 1，t_v = t_fa(v)/p_v；
//   又 Σ_{c child of u} s_c = s_u − 1，于是
//     E[g] = Σ_{v∈sub(r)} t_v (s_v−1) / Σ_{v∈sub(r)} t_v s_v 。
//
//   掺 x 克后 p_v = ((a_v+x) mod n)/n。若某点 r 权值归零则 p_r=0、r 永不上跳，
//   sub(r) 封闭、长期质量全落在 sub(r) 内 ⇒ r 成为新的等效根。a 是 0..n−1 的排列，
//   故每个 x 恰好对应唯一 r，且 r 遍历所有点：
//     答案 = max_r E(r)，以 r 为根取 p_v = ((a_v − a_r) mod n)/n。
//
// 复杂度：Σ_r |sub(r)| = n + Σ_v depth(v)；题面保证数据随机（随机递归树，
//   Σdepth = O(n log n)），实测 n=5e5 约 7.7e6 次访问。
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

#ifdef UOJ96_CHECK
#include <cassert>
static long long g_visits = 0;  // 子树访问总次数
static long long g_oob = 0;     // 越界计数（必须 0）
#define ABORT_IF(c) do { if (!(c)) { fprintf(stderr, "CHECK FAIL: %s @%d\n", #c, __LINE__); abort(); } } while (0)
#else
#define ABORT_IF(c) ((void)0)
#endif

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<int> fa(n + 1, 0), a(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &fa[i]) != 1) return 0;
    }
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &a[i]) != 1) return 0;
    }

#ifdef UOJ96_CHECK
    ABORT_IF(n >= 2);
    ABORT_IF(fa[1] == 0);                       // 根无父亲
    for (int i = 2; i <= n; i++) ABORT_IF(fa[i] >= 1 && fa[i] < i);
    {
        vector<char> seen(n, 0);
        for (int i = 1; i <= n; i++) {
            ABORT_IF(a[i] >= 0 && a[i] < n);
            ABORT_IF(!seen[a[i]]);              // a 是 0..n-1 的排列
            seen[a[i]] = 1;
        }
    }
#endif

    // 子树大小：fa[i] < i，倒序累加
    vector<int> sz(n + 1, 1);
    for (int i = n; i >= 2; i--) sz[fa[i]] += sz[i];
    ABORT_IF(sz[1] == n);

    // children 扁平 CSR：cs[start[u] .. start[u]+cnt[u]-1]
    vector<int> cnt(n + 2, 0), start(n + 2, 0), cur(n + 2, 0), cs(n + 2, 0);
    for (int i = 2; i <= n; i++) cnt[fa[i]]++;
    start[1] = 1;
    for (int u = 2; u <= n; u++) start[u] = start[u - 1] + cnt[u - 1];
    for (int u = 1; u <= n; u++) cur[u] = start[u];
    for (int i = 2; i <= n; i++) cs[cur[fa[i]]++] = i;
    ABORT_IF(start[n] + cnt[n] - 1 == n - 1);

    // logtab[v] = log(v/n)
    vector<double> logtab(n + 1, 0.0);
    for (int v = 1; v <= n; v++) logtab[v] = log((double)v / (double)n);

    vector<double> Lv(n + 1, 0.0);
    vector<int> stk(n + 1, 0);
    double best = 0.0;

    for (int r = 1; r <= n; r++) {
        int top = 0;
        stk[top++] = r;
        Lv[r] = 0.0;
        double mx = 0.0;
        const int ar = a[r];
        for (int idx = 0; idx < top; idx++) {   // BFS 序：父的 Lv 先算好
            int u = stk[idx];
            double lu = Lv[u];
            int e = start[u], en = start[u] + cnt[u];
            for (; e < en; e++) {
                int c = cs[e];
                int val = a[c] - ar;
                if (val < 0) val += n;
                // a 为排列 ⇒ c != r 时 1 <= val <= n-1（不会出现 log(0)）
#ifdef UOJ96_CHECK
                g_visits++;
                if (val <= 0 || val >= n) g_oob++;
#endif
                double lc = lu - logtab[val];
                Lv[c] = lc;
                if (lc > mx) mx = lc;
                stk[top++] = c;
            }
        }
        ABORT_IF(top >= 1 && top <= n);
        double num = 0.0, den = 0.0;
        for (int i = 0; i < top; i++) {
            int u = stk[i];
            double e = exp(Lv[u] - mx);
            num += e * (double)(sz[u] - 1);
            den += e * (double)sz[u];
        }
        ABORT_IF(num == num && den == den);     // 非 NaN
        ABORT_IF(den > 0.0);
        double val = num / den;
        ABORT_IF(val >= -1e-12 && val <= 1.0 + 1e-9);
        if (val > best) best = val;
    }

    ABORT_IF(best >= 0.0 && best <= 1.0);
#ifdef UOJ96_CHECK
    fprintf(stderr, "CHECK ok: n=%d visits=%lld oob=%lld best=%.15f\n",
            n, g_visits, g_oob, best);
#endif
    printf("%.12f\n", best);
    return 0;
}
