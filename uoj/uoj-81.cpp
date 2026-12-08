// UOJ #81 一般图最大权匹配
// 算法: 带权带花树（Edmonds primal-dual + 缩花），O(n^3)
// 实现参考: OI-Wiki《一般图最大权匹配》(CC BY-SA 4.0) 的参考实现，按本题输入输出改写并做过验证
// 输入: n, m; 随后 m 行 (v,u,w) 无向边, n<=400, m<=79800, w<=5e8
// 输出: 第一行最大权值和; 第二行 n 个整数(配偶编号, 无则 0)
#include <cstdio>
#include <cstring>
#include <climits>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

static const long long INF = (long long)4e18;
static const int MAXN = 400;

struct edge {
    int u, v, w;
    edge() {}
    edge(int u, int v, int w) : u(u), v(v), w(w) {}
};

static int n, n_x;
static edge g[MAXN * 2 + 1][MAXN * 2 + 1];
static vector<int> flower[MAXN * 2 + 1];
static long long lab[MAXN * 2 + 1];
static int match_[MAXN * 2 + 1], slack[MAXN * 2 + 1], st[MAXN * 2 + 1], pa[MAXN * 2 + 1];
static int flower_from[MAXN * 2 + 1][MAXN + 1], S[MAXN * 2 + 1], vis_[MAXN * 2 + 1];
static queue<int> q;

static long long e_delta(const edge &e) {
    return lab[e.u] + lab[e.v] - (long long)g[e.u][e.v].w * 2;
}

static void update_slack(int u, int x) {
    if (!slack[x] || e_delta(g[u][x]) < e_delta(g[slack[x]][x])) slack[x] = u;
}

static void set_slack(int x) {
    slack[x] = 0;
    for (int u = 1; u <= n; ++u)
        if (g[u][x].w > 0 && st[u] != x && S[st[u]] == 0) update_slack(u, x);
}

static void q_push(int x) {
    if (x <= n) q.push(x);
    else for (size_t i = 0; i < flower[x].size(); i++) q_push(flower[x][i]);
}

static void set_st(int x, int b) {
    st[x] = b;
    if (x > n) for (size_t i = 0; i < flower[x].size(); ++i) set_st(flower[x][i], b);
}

static int get_pr(int b, int xr) {
    int pr = (int)(find(flower[b].begin(), flower[b].end(), xr) - flower[b].begin());
    if (pr % 2 == 1) {
        reverse(flower[b].begin() + 1, flower[b].end());
        return (int)flower[b].size() - pr;
    }
    return pr;
}

static void set_match(int u, int v) {
    match_[u] = g[u][v].v;
    if (u > n) {
        edge e = g[u][v];
        int xr = flower_from[u][e.u];
        int pr = get_pr(u, xr);
        for (int i = 0; i < pr; ++i) set_match(flower[u][i], flower[u][i ^ 1]);
        set_match(xr, v);
        rotate(flower[u].begin(), flower[u].begin() + pr, flower[u].end());
    }
}

static void augment(int u, int v) {
    for (;;) {
        int xnv = st[match_[u]];
        set_match(u, v);
        if (!xnv) return;
        set_match(xnv, st[pa[xnv]]);
        u = st[pa[xnv]];
        v = xnv;
    }
}

static int get_lca(int u, int v) {
    static int t = 0;
    for (++t; u || v; swap(u, v)) {
        if (u == 0) continue;
        if (vis_[u] == t) return u;
        vis_[u] = t;
        u = st[match_[u]];
        if (u) u = st[pa[u]];
    }
    return 0;
}

static void add_blossom(int u, int lca, int v) {
    int b = n + 1;
    while (b <= n_x && st[b]) ++b;
    if (b > n_x) ++n_x;
    lab[b] = 0;
    S[b] = 0;
    match_[b] = match_[lca];
    flower[b].clear();
    flower[b].push_back(lca);
    for (int x = u, y; x != lca; x = st[pa[y]]) {
        flower[b].push_back(x);
        y = st[match_[x]];
        flower[b].push_back(y);
        q_push(y);
    }
    reverse(flower[b].begin() + 1, flower[b].end());
    for (int x = v, y; x != lca; x = st[pa[y]]) {
        flower[b].push_back(x);
        y = st[match_[x]];
        flower[b].push_back(y);
        q_push(y);
    }
    set_st(b, b);
    for (int x = 1; x <= n_x; ++x) { g[b][x].w = 0; g[x][b].w = 0; }
    for (int x = 1; x <= n; ++x) flower_from[b][x] = 0;
    for (size_t i = 0; i < flower[b].size(); ++i) {
        int xs = flower[b][i];
        for (int x = 1; x <= n_x; ++x) {
            if (g[b][x].w == 0 || e_delta(g[xs][x]) < e_delta(g[b][x])) {
                g[b][x] = g[xs][x];
                g[x][b] = g[x][xs];
            }
        }
        for (int x = 1; x <= n; ++x)
            if (flower_from[xs][x]) flower_from[b][x] = xs;
    }
    set_slack(b);
}

static void expand_blossom(int b) {
    for (size_t i = 0; i < flower[b].size(); ++i) set_st(flower[b][i], flower[b][i]);
    int xr = flower_from[b][g[b][pa[b]].u];
    int pr = get_pr(b, xr);
    for (int i = 0; i < pr; i += 2) {
        int xs = flower[b][i];
        int xns = flower[b][i + 1];
        pa[xs] = g[xns][xs].u;
        S[xs] = 1;
        S[xns] = 0;
        slack[xs] = 0;
        set_slack(xns);
        q_push(xns);
    }
    S[xr] = 1;
    pa[xr] = pa[b];
    for (size_t i = pr + 1; i < flower[b].size(); ++i) {
        int xs = flower[b][i];
        S[xs] = -1;
        set_slack(xs);
    }
    st[b] = 0;
}

static bool on_found_edge(const edge &e) {
    int u = st[e.u], v = st[e.v];
    if (S[v] == -1) {
        pa[v] = e.u;
        S[v] = 1;
        int nu = st[match_[v]];
        slack[v] = 0;
        slack[nu] = 0;
        S[nu] = 0;
        q_push(nu);
    } else if (S[v] == 0) {
        int lca = get_lca(u, v);
        if (!lca) {
            augment(u, v);
            augment(v, u);
            return true;
        } else add_blossom(u, lca, v);
    }
    return false;
}

static bool matching() {
    memset(S + 1, -1, sizeof(int) * (size_t)n_x);
    memset(slack + 1, 0, sizeof(int) * (size_t)n_x);
    q = queue<int>();
    for (int x = 1; x <= n_x; ++x)
        if (st[x] == x && !match_[x]) { pa[x] = 0; S[x] = 0; q_push(x); }
    if (q.empty()) return false;
    for (;;) {
        while (q.size()) {
            int u = q.front();
            q.pop();
            if (S[st[u]] == 1) continue;
            for (int v = 1; v <= n; ++v) {
                if (g[u][v].w > 0 && st[u] != st[v]) {
                    if (e_delta(g[u][v]) == 0) {
                        if (on_found_edge(g[u][v])) return true;
                    } else update_slack(u, st[v]);
                }
            }
        }
        long long d = INF;
        for (int u = 1; u <= n; ++u)
            if (S[st[u]] == 0) d = min(d, lab[u]);
        for (int b = n + 1; b <= n_x; ++b)
            if (st[b] == b && S[b] == 1) d = min(d, lab[b] / 2);
        for (int x = 1; x <= n_x; ++x)
            if (st[x] == x && slack[x]) {
                if (S[x] == -1) d = min(d, e_delta(g[slack[x]][x]));
                else if (S[x] == 0) d = min(d, e_delta(g[slack[x]][x]) / 2);
            }
        for (int u = 1; u <= n; ++u) {
            if (S[st[u]] == 0) {
                if (lab[u] == d) return false;
                lab[u] -= d;
            } else if (S[st[u]] == 1) lab[u] += d;
        }
        for (int b = n + 1; b <= n_x; ++b) {
            if (st[b] == b) {
                if (S[st[b]] == 0) lab[b] += d * 2;
                else if (S[st[b]] == 1) lab[b] -= d * 2;
            }
        }
        q = queue<int>();
        for (int x = 1; x <= n_x; ++x)
            if (st[x] == x && slack[x] && st[slack[x]] != x && e_delta(g[slack[x]][x]) == 0)
                if (on_found_edge(g[slack[x]][x])) return true;
        for (int b = n + 1; b <= n_x; ++b)
            if (st[b] == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);
    }
}

static long long weight_blossom() {
    memset(match_ + 1, 0, sizeof(int) * (size_t)n);
    n_x = n;
    long long tot_weight = 0;
    for (int u = 0; u <= n; ++u) { st[u] = u; flower[u].clear(); }
    int w_max = 0;
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v) {
            flower_from[u][v] = (u == v ? u : 0);
            w_max = max(w_max, g[u][v].w);
        }
    for (int u = 1; u <= n; ++u) lab[u] = w_max;
    while (matching()) {}
    for (int u = 1; u <= n; ++u)
        if (match_[u] && match_[u] < u) tot_weight += g[u][match_[u]].w;
    return tot_weight;
}

int main() {
    int m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n <= 0) { printf("0\n\n"); return 0; }
    if (n > MAXN) n = MAXN;
    // 初始化: 不存在的边权为 0
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v) g[u][v] = edge(u, v, 0);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0, w = 0;
        if (scanf("%d %d %d", &u, &v, &w) != 3) break;
        if (u < 1 || u > n || v < 1 || v > n || u == v) continue;
        g[u][v] = edge(u, v, w);
        g[v][u] = edge(v, u, w);   // 反向边必须交换端点, 否则 set_match 取到的配偶是自己
    }
    long long ans = weight_blossom();
    printf("%lld\n", ans);
    for (int i = 1; i <= n; ++i) printf("%d%c", match_[i], i == n ? '\n' : ' ');
    return 0;
}
