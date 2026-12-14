#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    scanf("%d %d", &m, &n);
    vector<string> g(m);
    for (int i = 0; i < m; i++) cin >> g[i];

    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};
    auto dirOf = [](char c) {
        if (c == 'N') return 0;
        if (c == 'E') return 1;
        if (c == 'S') return 2;
        return 3;
    };

    const int INF = 1e9;
    vector<vector<int>> dist(m, vector<int>(n, INF));
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[0][0] = 0;
    pq.push(make_pair(0, 0));

    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int d = top.first, pos = top.second;
        int r = pos / n, c = pos % n;
        if (d != dist[r][c]) continue;
        if (r == m - 1 && c == n - 1) break;
        if (g[r][c] == 'X') continue;
        int init = dirOf(g[r][c]);
        for (int nd = 0; nd < 4; nd++) {
            int nr = r + dr[nd], nc = c + dc[nd];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
            int cost = (nd - init + 4) % 4;
            if (dist[nr][nc] > d + cost) {
                dist[nr][nc] = d + cost;
                pq.push(make_pair(dist[nr][nc], nr * n + nc));
            }
        }
    }

    int ans = dist[m - 1][n - 1];
    printf("%d\n", ans >= INF ? -1 : ans);
    return 0;
}
// Time: O(mn log(mn)), Memory: O(mn)
