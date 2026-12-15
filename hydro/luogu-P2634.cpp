#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcdll(ll a, ll b) {
    while (b) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<pair<int, int> > > adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        w %= 3;
        adj[x].push_back(make_pair(y, w));
        adj[y].push_back(make_pair(x, w));
    }

    // Build a rooted order iteratively to avoid deep recursion.
    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push_back(v);
        }
    }

    // cnt[u][r] = number of nodes in subtree of u whose distance to u is r (mod 3).
    vector<array<int, 3> > cnt(n + 1);
    ll ans = n; // pairs (u, u), distance 0

    for (int idx = n - 1; idx >= 0; --idx) {
        int u = order[idx];
        array<int, 3> cur = {1, 0, 0}; // u itself
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;
            if (parent[v] != u) continue;

            // Shift child's residues by the edge weight: distance from u.
            array<int, 3> d;
            for (int r = 0; r < 3; r++) {
                d[r] = cnt[v][(r - w + 3) % 3];
            }

            // Pairs between already merged part and this child's subtree.
            ll cross = 0;
            for (int r = 0; r < 3; r++) {
                cross += (ll)cur[r] * d[(3 - r) % 3];
            }
            ans += 2 * cross; // both orders

            for (int r = 0; r < 3; r++) cur[r] += d[r];
        }
        cnt[u] = cur;
    }

    ll total = (ll)n * n;
    ll g = gcdll(ans, total);
    cout << ans / g << "/" << total / g << "\n";
    return 0;
}
