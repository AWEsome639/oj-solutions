#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m, o;
vector<int> parent;
int find(int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> o;
    vector<pair<ll,ll>> rooms(n), orders(m);
    for (int i = 0; i < n; ++i) cin >> rooms[i].second >> rooms[i].first; // c, p
    for (int i = 0; i < m; ++i) cin >> orders[i].first >> orders[i].second; // v, d

    sort(rooms.begin(), rooms.end()); // by p ascending
    sort(orders.begin(), orders.end(), [](const pair<ll,ll> &a, const pair<ll,ll> &b) {
        return a.first > b.first;
    });

    parent.resize(n + 1);
    for (int i = 0; i <= n; ++i) parent[i] = i;

    vector<ll> profit;
    vector<ll> ps(n);
    for (int i = 0; i < n; ++i) ps[i] = rooms[i].first;

    for (auto &ord : orders) {
        ll v = ord.first, d = ord.second;
        int idx = lower_bound(ps.begin(), ps.end(), d) - ps.begin();
        if (idx >= n) continue;
        int r = find(idx);
        if (r >= n) continue;
        profit.push_back(v - rooms[r].second);
        parent[r] = find(r + 1);
    }

    sort(profit.rbegin(), profit.rend());
    ll ans = 0;
    for (int i = 0; i < min((int)profit.size(), o); ++i) {
        if (profit[i] <= 0) break;
        ans += profit[i];
    }
    cout << ans << '\n';
    return 0;
}
// Time: O((n+m) log n), Memory: O(n+m)
