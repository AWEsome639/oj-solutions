// LOJ 571 「LibreOJ Round #11」Misaka Network 与 Accelerator
// 2-SAT：变量 x_i = 是否与 i 直接通信。
//   条件 (a,type) 令 S_a = { b : L <= dist(a,b) <= R }，则
//     type0: ¬x_a -> ∀b∈S_a ¬x_b   即子句 (x_a ∨ ¬x_b)
//     type1: ¬x_a -> ∀b∈S_a  x_b   即子句 (x_a ∨  x_b)
//     type2:  x_a -> ∀b∈S_a ¬x_b   即子句 (¬x_a ∨ ¬x_b)
//     type3:  x_a -> ∀b∈S_a  x_b   即子句 (¬x_a ∨  x_b)
//   建蕴含图跑 SCC，若某变量正负文字同 SCC 则 NO。
// 注：距离用 "对每个出现过的 a 做一次 BFS" 求出，复杂度 O(∑|S_a|)。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

int N, M, L, R;
vector<vector<int> > adj;
vector<int> dist;
vector<int> bfsq;

int main() {
    if (scanf("%d %d %d %d", &N, &M, &L, &R) != 4) return 0;
    adj.assign(N + 1, vector<int>());
    for (int i = 0; i < N - 1; i++) {
        int u, v; scanf("%d %d", &u, &v);
        adj[u].push_back(v); adj[v].push_back(u);
    }
    // 按 a 归组：同一个 a 只做一次 BFS
    vector<vector<int> > typesAt(N + 1);
    for (int i = 0; i < M; i++) {
        int a, t;
        scanf("%d %d", &a, &t);
        typesAt[a].push_back(t);
    }

    int V = 2 * N;                      // 文字 2*(i-1) = x_i, +1 = ¬x_i
    vector<vector<int> > g(V);
    dist.assign(N + 1, -1);
    bfsq.assign(N, 0);

    for (int a = 1; a <= N; a++) {
        if (typesAt[a].empty()) continue;
        int qh = 0, qt = 0;
        bfsq[qt++] = a; dist[a] = 0;
        while (qh < qt) {
            int u = bfsq[qh++];
            for (size_t e = 0; e < adj[u].size(); e++) {
                int v = adj[u][e];
                if (dist[v] < 0) { dist[v] = dist[u] + 1; bfsq[qt++] = v; }
            }
        }
        int la = 2 * (a - 1), na = la + 1;
        for (size_t ti = 0; ti < typesAt[a].size(); ti++) {
            int t = typesAt[a][ti];
            for (int b = 1; b <= N; b++) {
                int d = dist[b];
                if (d >= L && d <= R) {
                    int lb = 2 * (b - 1), nb = lb + 1;
                    int p, q;
                    if (t == 0) { p = la; q = nb; }
                    else if (t == 1) { p = la; q = lb; }
                    else if (t == 2) { p = na; q = nb; }
                    else { p = na; q = lb; }
                    g[p ^ 1].push_back(q);
                    g[q ^ 1].push_back(p);
                }
            }
        }
        for (int b = 1; b <= N; b++) dist[b] = -1;
    }

    // 迭代 Tarjan（记录每点已扫描到的邻边位置，避免重复扫描）
    vector<int> idx(V, -1), low(V, 0), comp(V, -1), sstk, dfsStk, pos(V, 0);
    vector<char> inStk(V, 0);
    int timer = 0, ncomp = 0;
    sstk.reserve(V);
    for (int s = 0; s < V; s++) {
        if (idx[s] >= 0) continue;
        dfsStk.push_back(s);
        idx[s] = low[s] = timer++;
        sstk.push_back(s); inStk[s] = 1;
        while (!dfsStk.empty()) {
            int u = dfsStk.back();
            if (pos[u] < (int)g[u].size()) {
                int v = g[u][pos[u]++];
                if (idx[v] < 0) {
                    idx[v] = low[v] = timer++;
                    sstk.push_back(v); inStk[v] = 1;
                    dfsStk.push_back(v);
                } else if (inStk[v]) {
                    if (idx[v] < low[u]) low[u] = idx[v];
                }
                continue;
            }
            dfsStk.pop_back();
            if (low[u] == idx[u]) {
                while (true) {
                    int w = sstk.back(); sstk.pop_back(); inStk[w] = 0;
                    comp[w] = ncomp;
                    if (w == u) break;
                }
                ncomp++;
            }
            if (!dfsStk.empty()) {
                int p = dfsStk.back();
                if (low[u] < low[p]) low[p] = low[u];
            }
        }
    }
    bool ok = true;
    for (int i = 0; i < N; i++) if (comp[2 * i] == comp[2 * i + 1]) { ok = false; break; }
    printf(ok ? "YES\n" : "NO\n");
    return 0;
}
