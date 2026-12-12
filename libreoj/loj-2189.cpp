#include <bits/stdc++.h>
using namespace std;

int n, m, q;
vector<pair<int, int>> seg[40005];
int dsuPar[5005], dsuSz[5005];
int comp;
vector<array<int, 3>> stk; // (x, y, oldSizeX)

int find(int x) {
    while (dsuPar[x] != x) x = dsuPar[x];
    return x;
}

void unite(int u, int v) {
    u = find(u); v = find(v);
    if (u == v) return;
    if (dsuSz[u] < dsuSz[v]) swap(u, v);
    stk.push_back({u, v, dsuSz[u]});
    dsuPar[v] = u;
    dsuSz[u] += dsuSz[v];
    --comp;
}

void rollback(int snapshot) {
    while ((int)stk.size() > snapshot) {
        array<int, 3> a = stk.back();
        stk.pop_back();
        dsuPar[a[1]] = a[1];
        dsuSz[a[0]] = a[2];
        ++comp;
    }
}

void addEdge(int node, int l, int r, int ql, int qr, pair<int, int> e) {
    if (ql > qr) return;
    if (ql <= l && r <= qr) {
        seg[node].push_back(e);
        return;
    }
    int mid = (l + r) / 2;
    if (ql <= mid) addEdge(node * 2, l, mid, ql, qr, e);
    if (qr > mid) addEdge(node * 2 + 1, mid + 1, r, ql, qr, e);
}

vector<int> ans;

void dfs(int node, int l, int r) {
    int snap = (int)stk.size();
    for (size_t i = 0; i < seg[node].size(); ++i)
        unite(seg[node][i].first, seg[node][i].second);
    if (l == r) {
        ans[l] = comp;
    } else {
        int mid = (l + r) / 2;
        dfs(node * 2, l, mid);
        dfs(node * 2 + 1, mid + 1, r);
    }
    rollback(snap);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    map<pair<int, int>, int> active;
    map<pair<int, int>, vector<pair<int, int>>> intervals;

    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v;
        if (u > v) swap(u, v);
        active[make_pair(u, v)] = 0;
    }

    cin >> q;
    vector<pair<char, pair<int, int>>> ops(q + 1);
    vector<int> queryAt;

    for (int i = 1; i <= q; ++i) {
        char c; cin >> c;
        ops[i].first = c;
        if (c == 'Q') {
            queryAt.push_back(i);
        } else {
            int u, v; cin >> u >> v;
            if (u > v) swap(u, v);
            pair<int, int> e = make_pair(u, v);
            ops[i].second = e;
            if (c == 'A') {
                active[e] = i;
            } else { // D
                int l = active[e];
                intervals[e].push_back(make_pair(l, i - 1));
                active.erase(e);
            }
        }
    }
    for (map<pair<int, int>, int>::iterator it = active.begin(); it != active.end(); ++it)
        intervals[it->first].push_back(make_pair(it->second, q));

    for (map<pair<int, int>, vector<pair<int, int>>>::iterator it = intervals.begin();
         it != intervals.end(); ++it) {
        for (size_t i = 0; i < it->second.size(); ++i)
            addEdge(1, 0, q, it->second[i].first, it->second[i].second, it->first);
    }

    for (int i = 1; i <= n; ++i) {
        dsuPar[i] = i;
        dsuSz[i] = 1;
    }
    comp = n;
    ans.assign(q + 1, 0);
    dfs(1, 0, q);

    for (size_t i = 0; i < queryAt.size(); ++i)
        cout << ans[queryAt[i]] << '\n';
    return 0;
}
