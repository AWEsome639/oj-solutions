#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<vector<pair<int, int> > > adj(n + 1);
        for (int i = 0; i < n - 1; i++) {
            int a, b, l;
            scanf("%d %d %d", &a, &b, &l);
            adj[a].push_back(make_pair(b, l));
            adj[b].push_back(make_pair(a, l));
        }
        vector<int> parent(n + 1, 0), order;
        order.reserve(n);
        vector<int> st;
        st.push_back(1);
        parent[1] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (size_t k = 0; k < adj[u].size(); k++) {
                int v = adj[u][k].first;
                if (v == parent[u]) continue;
                parent[v] = u;
                st.push_back(v);
            }
        }
        vector<ll> down(n + 1, 0);
        ll ans = 0;
        for (int idx = n - 1; idx >= 0; idx--) {
            int u = order[idx];
            ll top1 = 0, top2 = 0;
            for (size_t k = 0; k < adj[u].size(); k++) {
                int v = adj[u][k].first;
                int w = adj[u][k].second;
                if (parent[v] != u) continue;
                ll cand = down[v] + (ll)w;
                if (cand >= top1) { top2 = top1; top1 = cand; }
                else if (cand > top2) { top2 = cand; }
            }
            down[u] = top1;
            if (top1 + top2 > ans) ans = top1 + top2;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
