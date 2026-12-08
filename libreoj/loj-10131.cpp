// LibreOJ #10131 「一本通 4.4 例 2」暗的连锁
// 算法：树上边差分 + LCA（倍增）
// 复杂度：O((N+M) log N) 时间，O(N log N) 空间
//
// ── 正确性自证 ────────────────────────────────────────────────
// (1) 主要边 N-1 条、任意两点间存在仅由主要边构成的路径
//     ⇒ 主要边在 N 个点上无环且连通 ⇒ 恰好是一棵生成树 T。
// (2) 第一步砍树边 e：T-e 把点集分成 A、B 两棵子树，且 A 与 B 之间
//     只剩附加边相连（任何主要边都在 A 内或 B 内，因为树边只被 e 切断）。
//     设 cut(e) = 两端点分居 A、B 的附加边条数。
// (3) 第二步要恰好砍一条附加边 f 使整体断开。
//     · cut(e)=0：此时 A、B 已不连通，砍任意附加边（共 M 条，含两端都在
//       同一侧的那些，它们不影响 A/B 连通性）都算「再切断一条附加边」，
//       题目明确即使已经断成两截也必须再砍一条 ⇒ 方案数 M。
//     · cut(e)=1：只有唯一跨边 f 会重新连通 A、B，必须且只能砍它 ⇒ 1。
//     · cut(e)>=2：砍掉任意一条跨边后仍有跨边，A、B 仍连通 ⇒ 0。
//     故 answer = Σ_e [cut(e)==0 ? M : cut(e)==1 ? 1 : 0]。
// (4) cut(e) 的求法：对每条附加边 (u,v)，在树上把 u→v 的路径上每条边
//     的覆盖数 +1。edge-diff：d[u]++, d[v]++, d[lca(u,v)] -= 2，然后按
//     子树求和，节点 x 的子树和就是「x 到它父亲那条边」的 cut 值。
//     归纳：叶子处 d 只含以它为端点的路径贡献，恰等于跨该叶边的路径数；
//     合并子节点后 x 处的值 = 跨 x-parent(x) 的路径数（路径在 x 子树内
//     完全包含的部分互相抵消，只剩一端在内、一端在外者）。
// (5) 总方案数 = 对每条树边求和（两个切法有序、e 唯一确定方案），不重不漏。
// ─────────────────────────────────────────────────────────────
// 实现要点（防坑）：
// · 建树/求深度用迭代 BFS，避免 N=1e5 链时递归爆栈。
// · 子树和用 BFS 逆序累加，同样不用递归。
// · 倍增上界：LOG 满足 2^LOG > N，N<=1e5 ⇒ LOG<=17，移位量远小于 31，
//   不存在 `int >> b` (b>=32) 的 UB；比较用 1LL<<LOG 保证不溢出。
// · 答案量级：每条边贡献 <= M(2e5)，N 条边 <= 2e10 ⇒ long long；
//   差分数组同样用 long long（子树和可达 2*M）。
// · 输入规模 3e5 行，用 scanf 已足够；输出 %lld。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    vector<vector<int>> g(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    // ---- 倍增表规模：2^LOG > N（N>=1 时 LOG>=1）----
    int LOG = 1;
    while ((1LL << LOG) <= (long long)N) LOG++;   // N<=1e5 ⇒ LOG<=17

    vector<vector<int>> up(LOG, vector<int>(N + 1, 0));
    vector<int> depth(N + 1, 0), par(N + 1, 0), order;
    order.reserve(N);

    // ---- 迭代 BFS 定根(1)：父子关系、深度、BFS 序 ----
    vector<char> vis(N + 1, 0);
    {
        queue<int> q;
        q.push(1);
        vis[1] = 1;
        par[1] = 0;
        depth[1] = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (size_t i = 0; i < g[u].size(); i++) {
                int v = g[u][i];
                if (!vis[v]) {
                    vis[v] = 1;
                    par[v] = u;
                    depth[v] = depth[u] + 1;
                    q.push(v);
                }
            }
        }
    }
    for (int v = 1; v <= N; v++) up[0][v] = par[v];
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= N; v++) up[k][v] = up[k - 1][up[k - 1][v]];

    auto lca = [&](int a, int b) -> int {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++)
            if ((diff >> k) & 1) a = up[k][a];   // k < LOG <= 17
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        return up[0][a];
    };

    // ---- 树上边差分 ----
    vector<long long> d(N + 1, 0);
    for (int i = 0; i < M; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        int c = lca(a, b);
        d[a] += 1;
        d[b] += 1;
        d[c] -= 2;      // u=v 时 lca=u，净贡献为 0，天然不跨任何边
    }

    // ---- BFS 逆序求子树和：d[x] 即边 (x, par[x]) 的 cut 值 ----
    long long ans = 0;
    for (int i = (int)order.size() - 1; i >= 1; i--) {   // 跳过根（根无父边）
        int v = order[i];
        long long s = d[v];
        if (s == 0) ans += M;
        else if (s == 1) ans += 1;
        d[par[v]] += s;
    }
    printf("%lld\n", ans);
    return 0;
}
