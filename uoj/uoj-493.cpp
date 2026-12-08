// UOJ #493 【CSP-S 2019】树的重心
// 标准 IO（附件 404，无 xxx.h / grader.cpp -> 必须有 main）
//
// 题意：对每条边，删去后得到两侧子树，求两侧重心编号之和（两个重心都算），
//       对所有边求和输出。
//
// 做法（O(n log n)）：
//  以 1 为根。sz[u] 子树大小，hc[u] 重儿子，sibmax[u]/sibarg[u] = 兄弟中 sz 最大者;
//  D[u] = sz[u] - sibmax[u]。
//  (A) 下半部分 = 子树 v 的重心：沿 v 的重儿子链从上往下 sz 递减，
//      取「最深的 2*sz[w] >= sz[v] 的 w」，若取等则 w 与 fa[w] 都是重心。
//      链上节点在 HLD 里连续，直接二分。
//  (B) 上半部分 = 补集 T'（= 以 1 为根删掉子树 v，大小 N = n - sz[v]）的重心。
//      补集的重链（沿 csz 最大的儿子走）分两段：
//        第一段 = 根到 v 路径上的前缀 p_0..p_{i-1}（csz = sz - sz[v]），
//        在 p_{i-1} 处分叉到「路径孩子的兄弟中 sz 最大者」c，之后走原树重链（csz = sz）。
//      分叉点：p_i 处若 D[p_i] > sz[v]，则路径孩子的 csz 严格大于所有兄弟 -> 继续沿路径；
//      否则分叉。用 prefmin[u] = min(D[根..u]) 判「根..u 上有坏点」，配合倍增
//      求路径上最浅的坏点 = p_i，则 p_{i-1} = fa[p_i] 为分叉父，c = sibarg[p_i]。
//      答案 = 重链上「最深的 2*csz >= N」的点（若取等，再加它的父亲）。
//      段2 若存在（2*sz[c] >= N）则必在段2；否则退化为在祖先链上找最深的
//      2*(sz[w]-sz[v]) >= N 的 w。
//
//  注意上半部分重心不保证在 v 的祖先链上（会落到别的子树里），所以按上面
//  「补集重链」的走法来求，而不是在祖先上二分。
#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXN = 300005;
static const int LOGN = 20;  // 2^19 > 3e5

static int n;
static int eHead[MAXN], eNxt[MAXN << 1], eTo[MAXN << 1], eCnt;
static int fa[MAXN], sz[MAXN], hc[MAXN];
static int sibmaxv[MAXN], sibarg[MAXN], Dv[MAXN], prefminv[MAXN];
static int cid[MAXN], cpos[MAXN], cstart[MAXN], clen[MAXN], cnode[MAXN];
static int up[LOGN][MAXN];
static int ord[MAXN], stk[MAXN];

static inline void addEdge(int u, int v) {
    eTo[eCnt] = v; eNxt[eCnt] = eHead[u]; eHead[u] = eCnt++;
}

// 沿 x 的重儿子链往下，最深的满足 2*sz[w] >= thr 的 w；不存在返回 0
static inline int deepestOnChain(int x, long long thr) {
    int c = cid[x];
    int s = cstart[c] + cpos[x];
    int e = cstart[c] + clen[c] - 1;
    if (2LL * sz[cnode[s]] < thr) return 0;
    int lo = s, hi = e;
    while (lo < hi) {              // sz 沿链递减：二分最后一个满足的
        int mid = (lo + hi + 1) >> 1;
        if (2LL * sz[cnode[mid]] >= thr) lo = mid; else hi = mid - 1;
    }
    return cnode[lo];
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d", &n) != 1) return 0;
        eCnt = 0;
        for (int i = 1; i <= n; i++) eHead[i] = -1;
        for (int i = 1; i < n; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            addEdge(u, v); addEdge(v, u);
        }
        if (n <= 2) {           // n==1: 无边; n==2: 两边各 1 个点
            printf("%d\n", n == 1 ? 0 : 3);
            continue;
        }

        // ---- 迭代 DFS，求 fa / 先序 ----
        int olen = 0;
        int top = 0;
        stk[top++] = 1; fa[1] = 0;
        while (top) {
            int u = stk[--top];
            ord[olen++] = u;
            for (int e = eHead[u]; e != -1; e = eNxt[e]) {
                int v = eTo[e];
                if (v == fa[u]) continue;
                fa[v] = u;
                stk[top++] = v;
            }
        }

        // ---- sz / hc（逆先序）----
        for (int i = 1; i <= n; i++) { sz[i] = 1; hc[i] = 0; }
        for (int i = olen - 1; i >= 0; i--) {
            int u = ord[i];
            int p = fa[u];
            if (!p) continue;
            sz[p] += sz[u];
            if (!hc[p] || sz[u] > sz[hc[p]]) hc[p] = u;
        }

        // ---- 兄弟最大 / 次大 ----
        for (int u = 1; u <= n; u++) {
            int m1 = 0, m2 = 0, c1 = 0, c2 = 0;
            for (int e = eHead[u]; e != -1; e = eNxt[e]) {
                int v = eTo[e];
                if (v == fa[u]) continue;
                if (sz[v] > m1) { m2 = m1; c2 = c1; m1 = sz[v]; c1 = v; }
                else if (sz[v] > m2) { m2 = sz[v]; c2 = v; }
            }
            for (int e = eHead[u]; e != -1; e = eNxt[e]) {
                int v = eTo[e];
                if (v == fa[u]) continue;
                if (v == c1) { sibmaxv[v] = m2; sibarg[v] = c2; }
                else         { sibmaxv[v] = m1; sibarg[v] = c1; }
            }
        }

        // ---- D / prefmin（先序保证父在前）----
        Dv[1] = 1 << 30; prefminv[1] = 1 << 30;
        for (int i = 1; i < olen; i++) {
            int u = ord[i];
            Dv[u] = sz[u] - sibmaxv[u];
            int m = prefminv[fa[u]];
            prefminv[u] = Dv[u] < m ? Dv[u] : m;
        }

        // ---- 倍增 ----
        for (int u = 1; u <= n; u++) up[0][u] = fa[u];
        for (int j = 1; j < LOGN; j++)
            for (int u = 1; u <= n; u++) up[j][u] = up[j - 1][up[j - 1][u]];

        // ---- HLD：重链连续存放 ----
        memset(clen, 0, sizeof(int) * (n + 1));
        int idx = 0, ccnt = 0;
        for (int x = 1; x <= n; x++) {
            if (x != 1 && hc[fa[x]] == x) continue;   // 非链头
            int c = ccnt++;
            cstart[c] = idx;
            cid[x] = c; cpos[x] = 0; cnode[idx++] = x;
            int y = x, p = 0;
            while (hc[y]) {
                y = hc[y]; cid[y] = c; cpos[y] = ++p; cnode[idx++] = y;
            }
            clen[c] = p + 1;
        }

        // ---- 逐边统计 ----
        long long total = 0;
        for (int v = 2; v <= n; v++) {
            int S = sz[v];
            long long add = 0;

            // (A) 子树 v 的重心
            {
                int w = deepestOnChain(v, S);
                add += w;
                if (2LL * sz[w] == S) add += fa[w];
            }

            // (B) 补集的重心
            {
                long long N = (long long)n - S;
                // 根..v 上最浅的坏点（D <= S），必存在（D[v] <= sz[v] = S）
                int cur = v;
                for (int j = LOGN - 1; j >= 0; j--) {
                    int anc = up[j][cur];
                    if (anc && prefminv[anc] <= S) cur = anc;
                }
                int p = fa[cur];            // 分叉父 p_{i-1}
                int c = sibarg[cur];        // 分叉进入的孩子
                if (c && 2LL * sz[c] >= N) {
                    int w = deepestOnChain(c, N);
                    add += w;
                    if (2LL * sz[w] == N) add += fa[w];
                } else {
                    long long thr = N + 2LL * S;      // 2*(sz[w]-S) >= N
                    int w;
                    if (2LL * sz[p] >= thr) w = p;
                    else {
                        int q = p;
                        for (int j = LOGN - 1; j >= 0; j--) {
                            int anc = up[j][q];
                            if (anc && 2LL * sz[anc] < thr) q = anc;
                        }
                        w = fa[q];
                    }
                    add += w;
                    if (2LL * (sz[w] - S) == N) add += fa[w];
                }
            }
            total += add;
        }
        printf("%lld\n", total);
    }
    return 0;
}
