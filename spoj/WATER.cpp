#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<vector<int> > h(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) scanf("%d", &h[i][j]);
        vector<vector<char> > vis(n, vector<char>(m, 0));
        priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
                    vis[i][j] = 1;
                    pq.push(make_pair(h[i][j], i * m + j));
                }
            }
        }
        ll water = 0;
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        while (!pq.empty()) {
            pair<int, int> top = pq.top();
            pq.pop();
            int level = top.first;
            int r = top.second / m, c = top.second % m;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m || vis[nr][nc]) continue;
                vis[nr][nc] = 1;
                if (h[nr][nc] < level) {
                    water += (ll)(level - h[nr][nc]);
                    pq.push(make_pair(level, nr * m + nc));
                } else {
                    pq.push(make_pair(h[nr][nc], nr * m + nc));
                }
            }
        }
        printf("%lld\n", water);
    }
    return 0;
}
