#include <bits/stdc++.h>
using namespace std;
static int calcVal(const vector<int>& top) {
    int k = 1;
    while ((int)top.size() >= k) {
        bool ok = true;
        for (int i = 0; i < k; i++) {
            if (top[i] < k - i) { ok = false; break; }
        }
        if (!ok) break;
        k++;
    }
    return k;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        int a, b; cin >> a >> b; --a; --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> parent(N, -1), order; order.reserve(N);
    parent[0] = -2;
    vector<int> st; st.push_back(0);
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) if (parent[v] == -1) { parent[v] = u; st.push_back(v); }
    }
    parent[0] = -1;
    const int KEEP = 20;
    vector<int> down(N, 1), up(N, 0);
    for (int idx = N - 1; idx >= 0; idx--) {
        int u = order[idx];
        vector<int> vals;
        for (int v : adj[u]) if (v != parent[u]) vals.push_back(down[v]);
        sort(vals.rbegin(), vals.rend());
        if ((int)vals.size() > KEEP) vals.resize(KEEP);
        down[u] = calcVal(vals);
    }
    int ans = 1;
    for (int u : order) {
        vector<pair<int,int>> br;
        br.reserve(adj[u].size());
        for (int v : adj[u]) br.push_back({v == parent[u] ? up[u] : down[v], v});
        sort(br.begin(), br.end(), [](const pair<int,int>& A, const pair<int,int>& B) { return A.first > B.first; });
        vector<int> top;
        for (auto& e : br) { if ((int)top.size() >= KEEP) break; top.push_back(e.first); }
        ans = max(ans, calcVal(top));
        for (int c : adj[u]) {
            if (c == parent[u]) continue;
            vector<int> tv;
            for (auto& e : br) {
                if (e.second == c) continue;
                if ((int)tv.size() >= KEEP) break;
                tv.push_back(e.first);
            }
            up[c] = calcVal(tv);
        }
    }
    cout << ans << '\n';
    return 0;
}
