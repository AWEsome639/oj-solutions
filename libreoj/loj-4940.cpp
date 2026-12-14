#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;

int n, m;
vector<vector<pair<int, ll>>> g;
vector<int> t;
vector<ll> d;
vector<char> isF, vis, wall, seen;

bool check(ll R, vector<int>& walls) {
    fill(isF.begin(), isF.end(), 0);
    fill(vis.begin(), vis.end(), 0);
    fill(wall.begin(), wall.end(), 0);
    queue<int> q;
    for (int v = 1; v <= n; ++v) {
        if (t[v] == -1) { isF[v] = 1; q.push(v); }
        else if (t[v] == 0 && d[v] > R) isF[v] = 1;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        for (auto &e : g[u]) {
            int v = e.first;
            if (isF[v] && !vis[v]) q.push(v);
        }
    }
    for (int u = 1; u <= n; ++u) {
        if (!vis[u]) continue;
        for (auto &e : g[u]) {
            int v = e.first;
            if (vis[v]) continue;
            if (t[v] == 1) return false;
            if (t[v] == 0) wall[v] = 1;
        }
    }
    int start = -1;
    for (int v = 1; v <= n; ++v) if (t[v] == 1) { start = v; break; }
    fill(seen.begin(), seen.end(), 0);
    queue<int> q2;
    q2.push(start); seen[start] = 1;
    while (!q2.empty()) {
        int u = q2.front(); q2.pop();
        for (auto &e : g[u]) {
            int v = e.first;
            if (wall[v] || seen[v] || t[v] == -1) continue;
            seen[v] = 1; q2.push(v);
        }
    }
    for (int v = 1; v <= n; ++v) {
        if (t[v] == 1 && !seen[v]) return false;
        if (t[v] == -1 && seen[v]) return false;
    }
    walls.clear();
    for (int v = 1; v <= n; ++v) if (wall[v]) walls.push_back(v);
    return true;
}

int main() {
    scanf("%d %d", &n, &m);
    g.assign(n + 1, {});
    t.resize(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &t[i]);
    for (int i = 0; i < m; ++i) {
        int a, b; ll l;
        scanf("%d %d %lld", &a, &b, &l);
        g[a].push_back({b, l});
        g[b].push_back({a, l});
    }
    d.assign(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    for (int v = 1; v <= n; ++v) {
        if (t[v] == 1) { d[v] = 0; pq.push({0, v}); }
    }
    while (!pq.empty()) {
        ll du = pq.top().first; int u = pq.top().second; pq.pop();
        if (du != d[u]) continue;
        for (auto &e : g[u]) {
            int v = e.first; ll w = e.second;
            if (d[v] > d[u] + w) {
                d[v] = d[u] + w;
                pq.push({d[v], v});
            }
        }
    }
    isF.assign(n + 1, 0);
    vis.assign(n + 1, 0);
    wall.assign(n + 1, 0);
    seen.assign(n + 1, 0);

    vector<ll> cand;
    for (int v = 1; v <= n; ++v)
        if (t[v] == 0) cand.push_back(d[v]);
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());

    vector<int> walls;
    if (!check(INF, walls)) { printf("-1\n"); return 0; }

    int lo = 0, hi = (int)cand.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (check(cand[mid], walls)) hi = mid;
        else lo = mid + 1;
    }
    check(cand[lo], walls);
    printf("%d\n", (int)walls.size());
    for (int i = 0; i < (int)walls.size(); ++i) {
        printf("%d%c", walls[i], i + 1 == (int)walls.size() ? '\n' : ' ');
    }
    return 0;
}
// Time: O((n + m) log n + |cand| (n + m)), Memory: O(n + m)
