#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<string> g(n);
    for (int i = 0; i < n; ++i) cin >> g[i];
    const int INF = 1e9;
    vector<int> dist(n * m, INF);
    deque<int> dq;
    auto idx = [&](int x, int y) { return x * m + y; };
    dist[0] = 0;
    dq.push_back(0);
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        int x = u / m, y = u % m;
        for (int t = 0; t < 4; ++t) {
            int nx = x + dx[t], ny = y + dy[t];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (g[nx][ny] == 'X') continue;
            int w = (dx[t] == -1 || dy[t] == -1) ? 1 : 0;
            int v = idx(nx, ny);
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    long long d = dist[n * m - 1];
    long long s = (long long)n + m - 2;
    long long best = LLONG_MAX, cnt = 0;
    for (int i = 0; i < k; ++i) {
        long long a, b;
        cin >> a >> b;
        long long cost = a * s + (a + b) * d;
        if (cost < best) { best = cost; cnt = 1; }
        else if (cost == best) ++cnt;
    }
    cout << best << ' ' << cnt << '\n';
    return 0;
}
// Time: O(nm), Memory: O(nm)
