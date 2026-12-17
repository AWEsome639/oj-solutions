#include <bits/stdc++.h>
using namespace std;

struct Node {
    int lc, rc, sum;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> a(n + 1);
    vector<int> vals;
    vals.reserve(n);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        vals.push_back(a[i]);
    }

    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int K = (int)vals.size();

    vector<int> pos(n + 1);
    for (int i = 1; i <= n; ++i) {
        pos[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
    }

    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    const int LOG = 20;
    vector<array<int, LOG>> up(n + 1);
    for (int i = 0; i <= n; ++i) up[i].fill(0);

    vector<int> depth(n + 1, 0);
    vector<int> root(n + 1, 0);

    vector<Node> tr;
    tr.reserve((size_t)(n + 5) * 20);
    tr.push_back({0, 0, 0});

    auto update = [&](auto&& self, int prev, int l, int r, int p) -> int {
        Node nd = tr[prev];
        int cur = (int)tr.size();
        tr.push_back(nd);
        ++tr[cur].sum;

        if (l == r) return cur;

        int mid = (l + r) >> 1;
        if (p <= mid) {
            int child = self(self, tr[prev].lc, l, mid, p);
            tr[cur].lc = child;
        } else {
            int child = self(self, tr[prev].rc, mid + 1, r, p);
            tr[cur].rc = child;
        }
        return cur;
    };

    queue<int> q;
    q.push(1);
    root[1] = update(update, 0, 1, K, pos[1]);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int to : g[v]) {
            if (to == up[v][0]) continue;

            depth[to] = depth[v] + 1;
            up[to][0] = v;
            for (int j = 1; j < LOG; ++j) {
                up[to][j] = up[up[to][j - 1]][j - 1];
            }

            root[to] = update(update, root[v], 1, K, pos[to]);
            q.push(to);
        }
    }

    auto getLca = [&](int u, int v) -> int {
        if (depth[u] < depth[v]) swap(u, v);

        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOG; ++j) {
            if (diff & (1 << j)) u = up[u][j];
        }

        if (u == v) return u;

        for (int j = LOG - 1; j >= 0; --j) {
            if (up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        }
        return up[u][0];
    };

    auto kth = [&](int u, int v, int k) -> int {
        int w = getLca(u, v);

        int a = root[u];
        int b = root[v];
        int c = root[w];
        int d = root[up[w][0]];

        int l = 1, r = K;
        while (l < r) {
            int mid = (l + r) >> 1;
            int cnt = tr[tr[a].lc].sum + tr[tr[b].lc].sum
                    - tr[tr[c].lc].sum - tr[tr[d].lc].sum;

            if (k <= cnt) {
                a = tr[a].lc;
                b = tr[b].lc;
                c = tr[c].lc;
                d = tr[d].lc;
                r = mid;
            } else {
                k -= cnt;
                a = tr[a].rc;
                b = tr[b].rc;
                c = tr[c].rc;
                d = tr[d].rc;
                l = mid + 1;
            }
        }

        return vals[l - 1];
    };

    int last = 0;
    for (int i = 0; i < m; ++i) {
        int u, v, k;
        cin >> u >> v >> k;

        u ^= last;
        int ans = kth(u, v, k);

        cout << ans << '\n';
        last = ans;
    }

    return 0;
}
