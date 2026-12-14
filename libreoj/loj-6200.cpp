#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 100005;
const int LOG = 18;

int n, m;
int a[N], b[N], col[N];
vector<int> g[N];
int dfn[N], sz[N], dep[N], par[N], up[N][LOG];
int idx = 0;

struct Node {
    int l, r, id, op;
};

int B;
vector<Node> qs;
ll ans[500005];
int cl[N], cr[N];
ll cur;

int lift(int x, int k) {
    for (int i = LOG - 1; i >= 0; --i)
        if (k >= (1 << i)) { k -= (1 << i); x = up[x][i]; }
    return x;
}

void addNode(int l1, int r1, int l2, int r2, int id, int op) {
    qs.push_back({l1 - 1, l2 - 1, id, op});
    qs.push_back({r1, r2, id, op});
    qs.push_back({r1, l2 - 1, id, -op});
    qs.push_back({l1 - 1, r2, id, -op});
}

vector<pair<int,int>> subtree(int x, int rt) {
    vector<pair<int,int>> res;
    if (x == rt) { res.push_back({1, n}); return res; }
    if (dfn[x] <= dfn[rt] && dfn[rt] <= dfn[x] + sz[x] - 1) {
        int u = lift(rt, dep[rt] - dep[x] - 1);
        if (dfn[u] - 1 >= 1) res.push_back({1, dfn[u] - 1});
        if (dfn[u] + sz[u] <= n) res.push_back({dfn[u] + sz[u], n});
    } else {
        res.push_back({dfn[x], dfn[x] + sz[x] - 1});
    }
    return res;
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; ++i) { scanf("%d", &a[i]); b[i] = a[i]; }
    sort(b + 1, b + n + 1);
    int len = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
        a[i] = lower_bound(b + 1, b + len + 1, a[i]) - b;

    for (int i = 1; i < n; ++i) {
        int u, v; scanf("%d %d", &u, &v);
        g[u].push_back(v); g[v].push_back(u);
    }

    // iterative DFS for dfn, parent, dep, order
    vector<int> order;
    order.reserve(n);
    stack<pair<int,int>> st;
    st.push({1, 0});
    par[1] = 0; dep[1] = 1;
    while (!st.empty()) {
        int u = st.top().first, p = st.top().second; st.pop();
        dfn[u] = ++idx;
        col[idx] = a[u];
        order.push_back(u);
        for (int v : g[u]) if (v != p) {
            par[v] = u; dep[v] = dep[u] + 1;
            st.push({v, u});
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i]; sz[u] = 1;
        for (int v : g[u]) if (par[v] == u) sz[u] += sz[v];
    }
    for (int u = 1; u <= n; ++u) up[u][0] = par[u];
    for (int j = 1; j < LOG; ++j)
        for (int u = 1; u <= n; ++u)
            up[u][j] = up[up[u][j-1]][j-1];

    int rt = 1;
    int tim = 0;
    for (int i = 0; i < m; ++i) {
        int op; scanf("%d", &op);
        if (op == 1) { scanf("%d", &rt); }
        else {
            int x, y; scanf("%d %d", &x, &y);
            ++tim;
            vector<pair<int,int>> px = subtree(x, rt);
            vector<pair<int,int>> py = subtree(y, rt);
            for (auto &j : px)
                for (auto &k : py)
                    addNode(j.first, j.second, k.first, k.second, tim, 1);
        }
    }

    B = max(1, (int)sqrt(n));
    sort(qs.begin(), qs.end(), [](const Node &x, const Node &y) {
        int bx = x.l / B, by = y.l / B;
        if (bx != by) return bx < by;
        return x.r < y.r;
    });

    int l = 0, r = 0;
    cur = 0;
    for (auto &nd : qs) {
        while (r < nd.r) { ++cr[col[++r]]; cur += cl[col[r]]; }
        while (r > nd.r) { --cr[col[r]]; cur -= cl[col[r]]; --r; }
        while (l < nd.l) { ++cl[col[++l]]; cur += cr[col[l]]; }
        while (l > nd.l) { --cl[col[l]]; cur -= cr[col[l]]; --l; }
        ans[nd.id] += 1ll * nd.op * cur;
    }

    for (int i = 1; i <= tim; ++i) printf("%lld\n", ans[i]);
    return 0;
}
