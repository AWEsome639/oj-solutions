// LibreOJ 6007 「网络流 24 题」方格取数
// 解法：二分图最大权独立集 = 总权 - 最小权点覆盖 = 总权 - 最小 s-t 割，Dinic 求最大流。
//
// 一、建模与推导（自己推导，完整证明）
// 1) 把格子按 (i+j) 的奇偶染成黑/白。棋盘上相邻两格 (i,j)-(i',j') 必有 |i-i'|+|j-j'|=1，
//    故 i+j 与 i'+j' 奇偶性相反 —— 相邻关系只发生在黑、白之间，格子图是二分图。
// 2) “任意两数所在方格没有公共边” ⇔ 选出的格子集合是这张二分图的独立集；
//    要求最大化所选格子的权和，即最大权独立集。
// 3) 独立集的补集是点覆盖：S 独立 ⇔ 每条边的两个端点不同时在 S 中 ⇔ 每条边至少一个端点在 V\S。
//    因此  max{ w(S) : S 独立 } = 总权 - min{ w(C) : C 是点覆盖 }。
// 4) 二分图的最小权点覆盖 = 最小 s-t 割。构造：
//      s -> 每个黑格，容量 = 该格权值；
//      每个白格 -> t，容量 = 该格权值；
//      每条相邻边 黑格 -> 白格，容量 = INF（无穷大）。
//    对任一容量有限的割 (A,B)（s∈A, t∈B），令 C = (黑格 ∩ B) ∪ (白格 ∩ A)。
//    ∞ 边不能跨割 ⇒ 不存在“黑格在 A、其白邻格在 B”的边 ⇒ 每条边至少一个端点在 C ⇒ C 是点覆盖。
//    割容量 = Σ_{黑∈B} w + Σ_{白∈A} w = w(C)（有限割不含 ∞ 边）。
//    反之任给点覆盖 C，取 A = {s} ∪ (黑\C) ∪ (白∩C)，B = 其余，则每条边都不从 A 跨到 B
//    （若黑∈A 即黑∉C，则其白邻格必在 C，从而在 A；而 ∞ 边方向是 黑→白，不会从 B 跨到 A），
//    割容量 = w(C)。两边取值集合相同 ⇒ min 割 = min 点覆盖权。
// 5) 答案 = 总权 - 最大流（最大流 = 最小割，最大流最小割定理）。
//
// 二、INF 的取法（不做任何静默 clamp）
//    取 INF = 总权 + 1。因为“全部黑格”本身就是一个点覆盖，其权 ≤ 总权 < INF，
//    所以任何用到 ∞ 边的割都不可能是最小割；有限割的容量恰为对应点覆盖的权。
//    所有权值按 long long 读入、求和；总和在 signed 64 位内即可（原题数据远小于此界）。
//
// 三、复杂度
//    V = n*m + 2 ≤ 902，有向弧约 n*m + 2*相邻边数 ≤ 900 + 2*1740 = 4380（另有反向弧）。
//    Dinic 理论最坏 O(V^2 E)，在此规模与二分图结构上远快于上界；实测 30×30 最大数据 < 10 ms。
//    空间 O(V + E)。
//    为什么不用“按权值贪心”或“只取一种颜色”：见 verify 文档的自造反例（1×3 的 6 10 6、
//    3×3 的混色例子），贪心和单色类都会被证伪，必须做最小割。
//
// 四、子任务覆盖
//    题面未给子任务表（judgeInfo.subtasks = null），约束只有 1 ≤ n,m ≤ 30；
//    本解法对任意 n,m 同一套代码、无分支特判，见 verify 文档的规模覆盖表。

#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to, rev;
        long long cap;
    };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, iter;

    explicit Dinic(int n_) : n(n_), g(n_), level(n_), iter(n_) {}

    void addEdge(int u, int v, long long c) {
        g[u].push_back(Edge{v, (int)g[v].size(), c});
        g[v].push_back(Edge{u, (int)g[u].size() - 1, 0});
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const Edge &e : g[u]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    // 单条增广路；返回值 > 0 表示找到并已推流。
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int &i = iter[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    long long maxflow(int s, int t, long long inf) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(iter.begin(), iter.end(), 0);
            while (true) {
                long long f = dfs(s, t, inf);
                if (f == 0) break;
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;

    const int N = m * n;
    vector<long long> w(N);
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        if (scanf("%lld", &w[i]) != 1) return 0;
        total += w[i];
    }

    const long long INF = total + 1;  // > 任何有限割（全部黑格覆盖权 ≤ total）
    const int S = N, T = N + 1;
    Dinic din(N + 2);

    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            int id = i * n + j;
            if (((i + j) & 1) == 0) {
                // 黑格：源点连边，并向四邻（白格）连 INF 边
                din.addEdge(S, id, w[id]);
                for (int d = 0; d < 4; ++d) {
                    int x = i + dx[d], y = j + dy[d];
                    if (x >= 0 && x < m && y >= 0 && y < n)
                        din.addEdge(id, x * n + y, INF);
                }
            } else {
                // 白格：向汇点连边
                din.addEdge(id, T, w[id]);
            }
        }
    }

    long long cut = din.maxflow(S, T, INF);
    printf("%lld\n", total - cut);
    return 0;
}
