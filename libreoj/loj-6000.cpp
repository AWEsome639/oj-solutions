// LibreOJ #6000 「网络流 24 题」搭配飞行员
// 做法：二分图最大匹配 ⇒ 拆成最大流，用 Dinic 求。
//
// 建模：源 S -> 正驾驶员 1..m（容量 1）；副驾驶员 m+1..n -> 汇 T（容量 1）；
//       对每条可同机边 (a,b)，连 a -> b（容量 1）。
//       一个整数可行流 f 对应匹配 { (a,b) : f(a,b)=1 }：若 (a,b) 与 (a,b') 同时为 1，
//       则 a 的流出 >= 2 而流入 <= 1，违反守恒。故每条正/副驾驶员至多出现一次。
//       最大流值 = 最大匹配大小（容量全为整数，Dinic 只沿整数残量增广，解是整数的）。
//
// 输入特殊之处：边数不定、无哨兵 ⇒ 必须读到 EOF（while (cin >> a >> b)）。
//
// 编译：g++ -std=c++14 -O2 -I/tmp/gshim -o /tmp/loj6000 work/easy/loj-6000.cpp

#include <bits/stdc++.h>
using namespace std;

// ---------- Dinic（整数容量，int 足够：n <= 100，流量 <= 100） ----------
struct Dinic {
    struct Edge {
        int to;    // 边指向的点
        int cap;   // 剩余容量
        int rev;   // 反向边在 g[to] 中的下标
    };

    int n;                 // 点数
    vector<vector<Edge> > g;
    vector<int> level;     // BFS 分层
    vector<int> iter;      // 当前弧

    explicit Dinic(int n_) : n(n_), g(n_), level(n_), iter(n_) {}

    // 加有向边 u->v，容量 c；同时加容量 0 的反向边 v->u。
    void addEdge(int u, int v, int c) {
        Edge a;
        a.to = v;
        a.cap = c;
        a.rev = (int)g[v].size();
        g[u].push_back(a);

        Edge b;
        b.to = u;
        b.cap = 0;
        b.rev = (int)g[u].size() - 1;
        g[v].push_back(b);
    }

    // BFS：只走剩余容量 > 0 的边，求 S 到各点的最短路层数。
    // 返回 true 表示汇点可达（即还有增广路）。
    bool bfs(int s, int t) {
        for (int i = 0; i < n; ++i) level[i] = -1;
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (size_t i = 0; i < g[u].size(); ++i) {
                const Edge &e = g[u][i];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    // DFS：沿 level[v] == level[u] + 1 的边推流，最多推 f。
    // iter[u] 是当前弧：推进不动的边下次直接跳过（本层次图内该边已饱和，不可再增广）。
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = iter[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            // 只沿层数恰好 +1 的边推进：一次 BFS 内所有增广路都是最短路。
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                int d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    // 反复 BFS 分层 + DFS 推阻塞流，直到汇点不可达。
    // 每轮最短路长度 >= 1 严格增大，至多 n 轮；总复杂度 O(n^2 * m)。
    int maxFlow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            for (int i = 0; i < n; ++i) iter[i] = 0;
            int d;
            while ((d = dfs(s, t, INT_MAX)) > 0) flow += d;
        }
        return flow;
    }
};

int main() {
    // 关同步提速；输入规模很小，纯属习惯。
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n = 0, m = 0;
    if (!(cin >> n >> m)) return 0;  // 空输入则直接结束（防御性，题面保证有首行）

    // 节点编号：0 = 源 S，1..n = 飞行员，n+1 = 汇 T。
    const int S = 0;
    const int T = n + 1;
    Dinic din(n + 2);

    // 源 -> 正驾驶员 1..m
    for (int a = 1; a <= m; ++a) din.addEdge(S, a, 1);
    // 副驾驶员 m+1..n -> 汇
    for (int b = m + 1; b <= n; ++b) din.addEdge(b, T, 1);

    // 去重表：题面未禁止同一对 (a,b) 出现多次。
    // 去重不改变答案——重边只是同一条容量 1 的边被重复添加，
    // 保留下来的边集完全相同，匹配可行域不变；去重只是省内存。
    vector<vector<char> > has(n + 1, vector<char>(n + 1, 0));

    int a = 0, b = 0;
    // 边数不定、没有终止哨兵 ⇒ 读到 EOF 为止。
    while (cin >> a >> b) {
        // 题面保证 a 是正驾驶员、b 是副驾驶员且 a < b；
        // 这里仍做合法性过滤，避免越界访问（不给用户崩溃，只是忽略脏行）。
        if (a < 1 || a > m || b < m + 1 || b > n) continue;
        if (has[a][b]) continue;
        has[a][b] = 1;
        din.addEdge(a, b, 1);
    }

    cout << din.maxFlow(S, T) << '\n';
    return 0;
}
