#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<ll> w(n + 1);
    for (int i = 1; i <= n; i++) cin >> w[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        if (a >= 1 && a <= n && b >= 1 && b <= n) { adj[a].push_back(b); adj[b].push_back(a); }
    }
    vector<vector<int>> ch(n + 1);
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    vector<int> par(n + 1, 0);
    st.push_back(1); par[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == par[u]) continue;
            par[v] = u;
            ch[u].push_back(v);
            st.push_back(v);
        }
    }
    vector<ll> down(n + 1, 0);
    vector<int> heavy(n + 1, 0);
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        ll best = 0; int bestChild = 0;
        for (int v : ch[u]) {
            if (down[v] > best) { best = down[v]; bestChild = v; }
        }
        heavy[u] = bestChild;
        down[u] = w[u] + best;
    }
    vector<ll> chains;
    chains.push_back(down[1]);
    for (int u : order) {
        for (int v : ch[u]) {
            if (v != heavy[u]) chains.push_back(down[v]);
        }
    }
    sort(chains.begin(), chains.end(), greater<ll>());
    ll ans = 0;
    for (int i = 0; i < (int)chains.size() && i < k; i++) ans += chains[i];
    cout << ans << "\n";
    return 0;
}
