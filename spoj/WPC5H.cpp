#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<vector<int>> adj(n);
        for (int i = 0; i < n - 1; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        vector<int> parent(n, -1), depth(n, 0), order;
        order.reserve(n);
        vector<int> st;
        st.push_back(0);
        parent[0] = -2;
        while (!st.empty()) {
            int v = st.back(); st.pop_back();
            order.push_back(v);
            for (int w : adj[v]) {
                if (w == parent[v]) continue;
                parent[w] = v;
                depth[w] = depth[v] + 1;
                st.push_back(w);
            }
        }
        parent[0] = -1;
        vector<int> sz(n, 1), heavy(n, -1);
        for (int idx = n - 1; idx >= 0; --idx) {
            int v = order[idx];
            int best = 0;
            for (int w : adj[v]) {
                if (parent[w] == v) {
                    sz[v] += sz[w];
                    if (sz[w] > best) { best = sz[w]; heavy[v] = w; }
                }
            }
        }
        vector<int> head(n), pos(n);
        int cur = 0;
        vector<pair<int,int>> stk;
        stk.push_back({0, 0});
        while (!stk.empty()) {
            auto pr = stk.back(); stk.pop_back();
            int v = pr.first, h = pr.second;
            for (int u = v; u != -1; u = heavy[u]) {
                head[u] = h;
                pos[u] = cur++;
                for (int w : adj[u]) {
                    if (parent[w] == u && w != heavy[u]) stk.push_back({w, w});
                }
            }
        }
        vector<long long> bit(n + 2, 0);
        auto bitAdd = [&](int idx, long long val) {
            for (++idx; idx <= n; idx += idx & -idx) bit[idx] += val;
        };
        auto rangeAdd = [&](int l, int r, long long val) {
            bitAdd(l, val);
            if (r + 1 < n) bitAdd(r + 1, -val);
        };
        auto pointQuery = [&](int idx) {
            long long res = 0;
            for (++idx; idx > 0; idx -= idx & -idx) res += bit[idx];
            return res;
        };
        auto pathAdd = [&](int u, int v, long long val) {
            while (head[u] != head[v]) {
                if (depth[head[u]] < depth[head[v]]) swap(u, v);
                rangeAdd(pos[head[u]], pos[u], val);
                u = parent[head[u]];
            }
            if (depth[u] > depth[v]) swap(u, v);
            rangeAdd(pos[u], pos[v], val);
        };
        int Q;
        scanf("%d", &Q);
        while (Q--) {
            int a, b, k;
            scanf("%d %d %d", &a, &b, &k);
            if (k >= 0) {
                if (k > 0) pathAdd(a, b, k);
            } else {
                out += to_string(pointQuery(pos[a])) + " " + to_string(pointQuery(pos[b])) + "\n";
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
