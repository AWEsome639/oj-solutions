// bzoj-P1644 [Usaco2007 Oct] Obstacle Course
// Minimum turns from A to B on an N x N grid; initial direction is free.
// 0-1 BFS on state (r, c, dir): continuing straight keeps cost 0, turning
// costs 1. Obstacle cells 'x' are blocked.
#include <cstdio>
#include <deque>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    vector<string> g(N);
    int ar = -1, ac = -1, br = -1, bc = -1;
    for (int i = 0; i < N; ++i) {
        char buf[128];
        scanf("%s", buf);
        g[i] = string(buf);
        for (int j = 0; j < N; ++j) {
            if (g[i][j] == 'A') { ar = i; ac = j; }
            else if (g[i][j] == 'B') { br = i; bc = j; }
        }
    }

    const int INF = 1e9;
    const int dr[4] = {-1, 0, 1, 0};
    const int dc[4] = {0, 1, 0, -1};

    vector<vector<vector<int>>> dist(N, vector<vector<int>>(N, vector<int>(4, INF)));
    deque<int> dq;

    for (int d = 0; d < 4; ++d) {
        dist[ar][ac][d] = 0;
        dq.push_back(ar * N * 4 + ac * 4 + d);
    }

    while (!dq.empty()) {
        int cur = dq.front(); dq.pop_front();
        int d = cur % 4;
        int c = (cur / 4) % N;
        int r = cur / (N * 4);

        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
            if (g[nr][nc] == 'x') continue;
            int w = (k == d) ? 0 : 1;
            int nd = dist[r][c][d] + w;
            if (nd < dist[nr][nc][k]) {
                dist[nr][nc][k] = nd;
                int ns = nr * N * 4 + nc * 4 + k;
                if (w == 0) dq.push_front(ns);
                else dq.push_back(ns);
            }
        }
    }

    int ans = INF;
    for (int d = 0; d < 4; ++d) ans = min(ans, dist[br][bc][d]);
    printf("%d\n", ans);
    return 0;
}
