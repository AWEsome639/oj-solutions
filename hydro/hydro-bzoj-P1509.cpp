#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<pair<int,ll>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v; ll t;
        cin >> u >> v >> t;
        adj[u].push_back({v, t});
        adj[v].push_back({u, t});
    }
    vector<int> parent(N + 1, 0), order;
    vector<ll> wpar(N + 1, 0);
    order.reserve(N);
    vector<int> st;
    st.push_back(1);
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (auto &e : adj[u]) {
            int v = e.first;
            if (v == parent[u]) continue;
            parent[v] = u;
            wpar[v] = e.second;
            st.push_back(v);
        }
    }
    vector<ll> down(N + 1, 0);
    for (int idx = N - 1; idx >= 0; idx--) {
        int u = order[idx];
        ll best = 0;
        for (auto &e : adj[u]) {
            int v = e.first;
            if (parent[v] != u) continue;
            best = max(best, e.second + down[v]);
        }
        down[u] = best;
    }
    vector<ll> up(N + 1, 0);
    ll ans = 0;
    for (int idx = 0; idx < N; idx++) {
        int u = order[idx];
        ll top1 = -1, top2 = -1, top3 = -1;
        int topChild = -1;
        for (auto &e : adj[u]) {
            int v = e.first;
            if (parent[v] != u) continue;
            ll val = e.second + down[v];
            if (val > top1) { top3 = top2; top2 = top1; top1 = val; topChild = v; }
            else if (val > top2) { top3 = top2; top2 = val; }
            else if (val > top3) { top3 = val; }
        }
        ll b1 = top1, b2 = top2, b3 = top3;
        if (u != 1) {
            ll pu = up[u];
            if (pu > b1) { b3 = b2; b2 = b1; b1 = pu; }
            else if (pu > b2) { b3 = b2; b2 = pu; }
            else if (pu > b3) { b3 = pu; }
        }
        if (b1 < 0) b1 = 0;
        if (b2 < 0) b2 = 0;
        if (b3 < 0) b3 = 0;
        ans = max(ans, b1 + 2 * b2 + b3);
        // compute up for children
        for (auto &e : adj[u]) {
            int v = e.first;
            if (parent[v] != u) continue;
            ll sib = (v == topChild) ? top2 : top1;
            ll bestOther = 0;
            if (u != 1) bestOther = max(bestOther, up[u]);
            if (sib > bestOther) bestOther = sib;
            up[v] = e.second + bestOther;
        }
    }
    cout << ans << "\n";
    return 0;
}
