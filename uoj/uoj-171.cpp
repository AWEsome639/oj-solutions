// UOJ #171 【WC2016】挑战NPC
// 建图 + 一般图最大匹配（带花树 / blossom）
// 每个筐拆成 3 个点，三点两两连边（内部三角形）；每个球连向它可以放入的筐的 3 个点。
// 最大匹配 M 满足 |M| = n + (半空筐数)，答案 = |M| - n。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXV = 1005;      // n<=3m<=300, 3m<=300 => V<=600
static const int MAXE = 200005;

int V;                             // 顶点编号 1..V
vector<int> g[MAXV];

int mate[MAXV], par[MAXV], bas[MAXV], tim[MAXV];
int que[4 * MAXV];
bool used[MAXV], inBl[MAXV];
int stamp = 0;

// 求 a,b 所在花的花根
int lcaOf(int a, int b) {
    ++stamp;
    while (true) {
        if (a) {
            a = bas[a];
            if (tim[a] == stamp) return a;
            tim[a] = stamp;
            a = par[mate[a]];
        }
        int t = a; a = b; b = t;   // swap
    }
}

// 把 x 到花根 b 的路径上的点缩进花，sh 为交替路上的下一个点
void markPath(int x, int b, int child) {
    while (bas[x] != b) {
        inBl[bas[x]] = inBl[bas[mate[x]]] = true;
        par[x] = child;
        child = mate[x];
        x = par[mate[x]];
    }
}

// 以 root（当前未匹配）为起点找增广路；找到则增广并返回路径终点（>0），否则返回 0
int findPath(int root) {
    for (int i = 1; i <= V; i++) { used[i] = false; par[i] = 0; bas[i] = i; }
    used[root] = true;
    int head = 0, tail = 0;
    que[tail++] = root;
    while (head < tail) {
        int x = que[head++];
        for (size_t k = 0; k < g[x].size(); k++) {
            int y = g[x][k];
            if (bas[x] == bas[y] || mate[x] == y) continue;
            if (y == root || (mate[y] && par[mate[y]])) {
                // 奇环（花）
                int b = lcaOf(x, y);
                for (int i = 1; i <= V; i++) inBl[i] = false;
                markPath(x, b, y);
                markPath(y, b, x);
                for (int i = 1; i <= V; i++)
                    if (inBl[bas[i]]) {
                        bas[i] = b;
                        if (!used[i]) { used[i] = true; que[tail++] = i; }
                    }
            } else if (!par[y]) {
                par[y] = x;
                if (!mate[y]) {
                    // 增广：沿交替路翻转
                    int u = y;
                    while (u) {
                        int v = par[u], w = mate[v];
                        mate[u] = v; mate[v] = u;
                        u = w;
                    }
                    return y;
                } else {
                    used[mate[y]] = true;
                    que[tail++] = mate[y];
                }
            }
        }
    }
    return 0;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<vector<int> > can;      // can[i] = 球 i 允许的筐编号（0-based）
    while (T--) {
        int n, m, e;
        if (scanf("%d %d %d", &n, &m, &e) != 3) return 0;
        V = n + 3 * m;
        for (int i = 1; i <= V; i++) { g[i].clear(); mate[i] = 0; }
        // 每个筐内部的三角形
        for (int j = 0; j < m; j++) {
            int a = n + 3 * j + 1, b = a + 1, c = a + 2;
            g[a].push_back(b); g[b].push_back(a);
            g[b].push_back(c); g[c].push_back(b);
            g[c].push_back(a); g[a].push_back(c);
        }
        can.assign(n + 1, vector<int>());
        for (int i = 0; i < e; i++) {
            int v, u;
            if (scanf("%d %d", &v, &u) != 2) return 0;
            int a = n + 3 * (u - 1) + 1;
            g[v].push_back(a);     g[a].push_back(v);
            g[v].push_back(a + 1); g[a + 1].push_back(v);
            g[v].push_back(a + 2); g[a + 2].push_back(v);
            can[v].push_back(u - 1);
        }
        // 先给球找增广路（保证 n 个球都在最大匹配里），再轮到筐拆出的点
        int matching = 0;
        while (true) {
            bool prog = false;
            for (int i = 1; i <= n; i++)
                if (!mate[i] && findPath(i)) { ++matching; prog = true; }
            if (!prog) {
                for (int i = n + 1; i <= V; i++)
                    if (!mate[i] && findPath(i)) { ++matching; prog = true; }
            }
            if (!prog) break;
        }
        // 由匹配还原放置方案
        vector<int> load(m, 0), put(n + 1, -1);
        for (int i = 1; i <= n; i++) {
            if (mate[i] > n && mate[i] <= V) {
                int b = (mate[i] - n - 1) / 3;
                put[i] = b; load[b]++;
            }
        }
        // 兜底（题面保证有合法方案，正常不会触发）
        for (int i = 1; i <= n; i++)
            if (put[i] < 0) {
                int best = -1;
                for (size_t k = 0; k < can[i].size(); k++) {
                    int b = can[i][k];
                    if (load[b] < 3 && (best < 0 || load[b] < load[best])) best = b;
                }
                if (best < 0 && !can[i].empty()) best = can[i][0];
                put[i] = best; if (best >= 0) load[best]++;
            }
        int ans = 0;
        for (int j = 0; j < m; j++) if (load[j] <= 1) ++ans;
        printf("%d\n", ans);
        for (int i = 1; i <= n; i++) printf("%d%c", put[i] + 1, i == n ? '\n' : ' ');
    }
    return 0;
}
