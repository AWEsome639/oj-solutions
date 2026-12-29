#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mygcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<pair<int,int>>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        w %= 3;
        adj[x].push_back({y, w});
        adj[y].push_back({x, w});
    }
    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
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
            st.push_back(v);
        }
    }
    vector<array<ll,3>> cnt(n + 1);
    ll pairs = 0;
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        cnt[u] = {1, 0, 0};
        for (auto &e : adj[u]) {
            int v = e.first;
            if (parent[v] != u) continue;
            int w = e.second;
            array<ll,3> sh = {0, 0, 0};
            for (int r = 0; r < 3; r++) sh[(r + w) % 3] += cnt[v][r];
            for (int r1 = 0; r1 < 3; r1++)
                for (int r2 = 0; r2 < 3; r2++)
                    if ((r1 + r2) % 3 == 0) pairs += cnt[u][r1] * sh[r2];
            for (int r = 0; r < 3; r++) cnt[u][r] += sh[r];
        }
    }
    ll good = (ll)n + 2 * pairs;
    ll total = (ll)n * n;
    ll g = mygcd(good, total);
    cout << (good / g) << "/" << (total / g) << "\n";
    return 0;
}
