// UOJ #618 【JOISC2021】聚会 2
// 标准输入输出。N<=2e5。
// 结论：
//   j 为奇数   -> 中位数唯一，答案 1
//   j = 2k 偶数 -> 答案 = 1 + (以重心为根、子树大小 sz >= k 的顶点集合 V_k 的直径)
//                  （V_k 为空/单点时答案为 1）
// 证明要点：使 sum d(v,s) 最小的 v 集合 = {v : T-v 的每个连通块内 S 的个数 <= j/2}；
//   相邻两点同为最小点要求两侧各恰 j/2 个 => 奇数 j 唯一；
//   偶数 j=2k 时最小点集合是一条路径，且只有两端点可在路径之外取 S，
//   于是路径端点 a,b 合法的充要条件是以重心为根时 sz(a)>=k 且 sz(b)>=k。
#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    std::vector<std::vector<int>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        --a; --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    std::vector<int> ans(N + 1, 1);   // 奇数 j 恒为 1
    if (N >= 2) {
        // 1) 任取 1 号点为根，求子树大小，找重心
        std::vector<int> par(N, -1), sz(N, 1), order, st;
        order.reserve(N); st.reserve(N);
        par[0] = 0;
        st.push_back(0);
        while (!st.empty()) {
            int v = st.back(); st.pop_back();
            order.push_back(v);
            for (size_t i = 0; i < adj[v].size(); i++) {
                int u = adj[v][i];
                if (par[u] == -1) { par[u] = v; st.push_back(u); }
            }
        }
        for (int i = N - 1; i >= 0; i--) {
            int v = order[i];
            if (par[v] != v) sz[par[v]] += sz[v];
        }
        int cent = 0;
        for (int v = 0; v < N; v++) {
            int mx = N - sz[v];
            for (size_t i = 0; i < adj[v].size(); i++) {
                int u = adj[v][i];
                if (par[u] == v && sz[u] > mx) mx = sz[u];
            }
            if (2 * mx <= N) { cent = v; break; }
        }
        // 2) 以重心为根，重算子树的 sz 与深度
        std::vector<int> p(N, -1), dep(N, 0);
        order.clear(); st.clear();
        p[cent] = cent;
        st.push_back(cent);
        while (!st.empty()) {
            int v = st.back(); st.pop_back();
            order.push_back(v);
            for (size_t i = 0; i < adj[v].size(); i++) {
                int u = adj[v][i];
                if (p[u] == -1) { p[u] = v; dep[u] = dep[v] + 1; st.push_back(u); }
            }
        }
        for (int i = 0; i < N; i++) sz[i] = 1;
        for (int i = N - 1; i >= 0; i--) {
            int v = order[i];
            if (p[v] != v) sz[p[v]] += sz[v];
        }
        // 3) 倍增 LCA
        int LOG = 1;
        while ((1 << LOG) <= N) LOG++;
        std::vector<std::vector<int>> up(LOG, std::vector<int>(N));
        for (int v = 0; v < N; v++) up[0][v] = p[v];
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < N; v++) up[j][v] = up[j - 1][up[j - 1][v]];
        int *depP = dep.data();
        int *upP[64];
        for (int j = 0; j < LOG; j++) upP[j] = up[j].data();
        struct LcaFun {
            int N, LOG;
            int *dep;
            int **up;
            int lca(int a, int b) const {
                if (dep[a] < dep[b]) { int t = a; a = b; b = t; }
                int d = dep[a] - dep[b];
                for (int j = 0; j < LOG; j++) if ((d >> j) & 1) a = up[j][a];
                if (a == b) return a;
                for (int j = LOG - 1; j >= 0; j--)
                    if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
                return up[0][a];
            }
            int dist(int a, int b) const {
                int c = lca(a, b);
                return dep[a] + dep[b] - 2 * dep[c];
            }
        } lf;
        lf.N = N; lf.LOG = LOG; lf.dep = depP; lf.up = upP;
        // 4) 按 sz 值分桶；从小 k 到大 k 逆序加入，增量维护直径
        std::vector<std::vector<int>> bySz(N + 1);
        for (int v = 0; v < N; v++)
            if (v != cent) bySz[sz[v]].push_back(v);
        int A = cent, B = cent, D = 0;
        for (int k = N / 2; k >= 1; k--) {
            const std::vector<int> &bucket = bySz[k];
            for (size_t i = 0; i < bucket.size(); i++) {
                int v = bucket[i];
                int da = lf.dist(v, A), db = lf.dist(v, B);
                if (da >= db) { if (da > D) { D = da; B = v; } }
                else { if (db > D) { D = db; A = v; } }
            }
            ans[2 * k] = D + 1;
        }
    }
    for (int j = 1; j <= N; j++) printf("%d\n", ans[j]);
    return 0;
}
