#include <bits/stdc++.h>
using namespace std;

int parent[1000005];

int find(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

bool unite(int u, int v) {
    u = find(u);
    v = find(v);
    if (u == v) return false;
    parent[u] = v;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int> > edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].first >> edges[i].second;
    }
    for (int i = 1; i <= n; i++) parent[i] = i;
    for (int i = 0; i < m; i++) {
        int u = edges[i].first, v = edges[i].second;
        if (u > k && v > k) unite(u, v);
    }
    vector<pair<int, int> > deleted;
    for (int i = 0; i < m; i++) {
        int u = edges[i].first, v = edges[i].second;
        if (u > k && v > k) continue;
        if (!unite(u, v)) deleted.push_back(make_pair(u, v));
    }
    cout << deleted.size() << "\n";
    for (size_t i = 0; i < deleted.size(); i++) {
        int u = deleted[i].first, v = deleted[i].second;
        if (u > v) swap(u, v);
        cout << u << " " << v << "\n";
    }
    return 0;
}
// Time: O(m alpha(n)), Memory: O(n)
