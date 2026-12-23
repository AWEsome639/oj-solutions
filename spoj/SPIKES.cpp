#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, j;
    while (scanf("%d %d %d", &n, &m, &j) == 3) {
        vector<string> g(n);
        for (int i = 0; i < n; ++i) {
            char buf[64];
            scanf("%s", buf);
            g[i] = buf;
        }
        pair<int,int> target{-1,-1};
        for (int i = 0; i < n; ++i)
            for (int k = 0; k < m; ++k)
                if (g[i][k] == 'x') target = {i,k};
        vector<int> dist(n * m, INT_MAX);
        deque<int> dq;
        int st = target.first * m + target.second;
        dist[st] = 0;
        dq.push_back(st);
        const int dr[4] = {-1,1,0,0}, dc[4] = {0,0,-1,1};
        while (!dq.empty()) {
            int v = dq.front(); dq.pop_front();
            int r = v / m, c = v % m;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                if (g[nr][nc] == '#') continue;
                int w = (g[nr][nc] == 's') ? 1 : 0;
                int nv = nr * m + nc;
                if (dist[v] + w < dist[nv]) {
                    dist[nv] = dist[v] + w;
                    if (w) dq.push_back(nv); else dq.push_front(nv);
                }
            }
        }
        int best = INT_MAX;
        for (int i = 0; i < n; ++i)
            for (int k = 0; k < m; ++k)
                if (g[i][k] == '@') best = min(best, dist[i * m + k]);
        if (best != INT_MAX && 2LL * best <= j) puts("SUCCESS");
        else puts("IMPOSSIBLE");
    }
    return 0;
}
