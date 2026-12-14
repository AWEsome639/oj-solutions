#include <bits/stdc++.h>
using namespace std;

int main() {
    int R, C;
    scanf("%d %d", &R, &C);
    vector<string> g(R);
    for (int i = 0; i < R; ++i) {
        static char buf[1005];
        scanf("%s", buf);
        g[i] = buf;
    }
    const int INF = 1e9;
    vector<vector<int> > dist(R, vector<int>(C, INF));
    deque<pair<int, int> > dq;
    dist[0][0] = 0;
    dq.push_back(make_pair(0, 0));
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    while (!dq.empty()) {
        pair<int, int> cur = dq.front(); dq.pop_front();
        int x = cur.first, y = cur.second;
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= R || ny < 0 || ny >= C) continue;
            if (g[nx][ny] == '*') continue;
            int w = (g[nx][ny] != g[x][y]) ? 1 : 0;
            if (dist[nx][ny] > dist[x][y] + w) {
                dist[nx][ny] = dist[x][y] + w;
                if (w == 0) dq.push_front(make_pair(nx, ny));
                else dq.push_back(make_pair(nx, ny));
            }
        }
    }
    int ans = 0;
    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j)
            if (g[i][j] != '*') ans = max(ans, dist[i][j]);
    printf("%d\n", ans + 1);
    return 0;
}
// Time: O(RC), Memory: O(RC)
