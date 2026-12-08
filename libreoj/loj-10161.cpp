// LOJ 10161 「一本通 5.2 练习 4」叶子的染色 (CQOI 2009)
// 无根树 m 个点，前 n 个点为叶子并给定 c_1..c_n；
// 选一个度数 > 1 的点作根，给若干点染黑(0)/白(1)，
// 要求根到每个叶子的路径上至少有一个有色点，且最后一个有色点颜色 == c_leaf；最小化染色点数。
//
// DP（自上而下递推）：
//   f[u][c] : 祖先中最近的有色点颜色为 c 时，子树 u 的最少染色点数
//   h[u]    : 上方没有有色点时，子树 u 需保证每条叶子路径有色点的最少染色点数
//   叶子：f[u][c] = (c == col[u] ? 0 : 1)，h[u] = 1
//   内部：S[d] = sum_{v child} f[v][d];  g[u] = 1 + min(S[0], S[1])
//         f[u][c] = min(S[c], g[u])           (不给 u 染色 / 给 u 染最优色)
//         h[u]    = min(g[u], sum_v h[v])     (给 u 染色 / 不给 u 染色)
//   答案 = h[root]。
#include <bits/stdc++.h>
using namespace std;
const int MAXM = 10005;

int head[MAXM], nxt[MAXM * 2], to[MAXM * 2], ecnt = 0;
int deg[MAXM];
int col[MAXM]; // 叶子颜色
int f[MAXM][2], h[MAXM];

static inline void addEdge(int u, int v) {
    to[++ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    if (!(cin >> m >> n)) return 0;
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        col[i] = x;
    }
    memset(head, 0, sizeof(head));
    for (int i = 1; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
        deg[a]++; deg[b]++;
    }
    if (m == 1) { cout << (n >= 1 ? 1 : 0) << '\n'; return 0; }

    // 选一个度数 > 1 的点作根；若不存在（m == 2 退化）则退化为 1 号点
    int root = 1;
    for (int i = 1; i <= m; ++i) {
        if (deg[i] > 1) { root = i; break; }
    }

    // 迭代 BFS 求 order 与 parent，避免递归爆栈
    static int order[MAXM], par[MAXM];
    int qh = 0, qt = 0;
    order[qt++] = root;
    par[root] = 0;
    while (qh < qt) {
        int u = order[qh++];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            order[qt++] = v;
        }
    }

    // 逆序处理
    for (int idx = qt - 1; idx >= 0; --idx) {
        int u = order[idx];
        bool hasChild = false;
        long long sum0 = 0, sum1 = 0, sumH = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            hasChild = true;
            sum0 += f[v][0];
            sum1 += f[v][1];
            sumH += h[v];
        }
        if (!hasChild) {
            // 叶子：需要把颜色补成 col[u]
            int c = (u <= n) ? col[u] : 0;
            f[u][0] = (c == 0 ? 0 : 1);
            f[u][1] = (c == 1 ? 0 : 1);
            h[u] = 1;
        } else {
            long long g = 1 + min(sum0, sum1);
            f[u][0] = (int)min(sum0, g);
            f[u][1] = (int)min(sum1, g);
            h[u] = (int)min(g, sumH);
        }
    }
    cout << h[root] << '\n';
    return 0;
}
