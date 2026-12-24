#include <bits/stdc++.h>
using namespace std;
int main() {
    int K;
    if (scanf("%d", &K) != 1) return 0;
    while (K--) {
        int M, N;
        scanf("%d %d", &M, &N);
        vector<vector<int>> g(M, vector<int>(N));
        for (int i = 0; i < M; ++i)
            for (int j = 0; j < N; ++j) scanf("%d", &g[i][j]);
        int a, b, T;
        scanf("%d %d %d", &a, &b, &T);
        --a; --b;
        const int INF = 1000000000;
        vector<vector<int>> dist(M, vector<int>(N, INF));
        typedef pair<int,int> Node; // (dist, id)
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        dist[0][0] = g[0][0];
        pq.push({dist[0][0], 0});
        const int dx[4] = {-1,1,0,0}, dy[4] = {0,0,-1,1};
        while (!pq.empty()) {
            Node cur = pq.top(); pq.pop();
            int d = cur.first, id = cur.second;
            int x = id / N, y = id % N;
            if (d != dist[x][y]) continue;
            if (x == a && y == b) break;
            for (int dir = 0; dir < 4; ++dir) {
                int nx = x + dx[dir], ny = y + dy[dir];
                if (nx < 0 || nx >= M || ny < 0 || ny >= N) continue;
                int nd = d + g[nx][ny];
                if (nd < dist[nx][ny]) {
                    dist[nx][ny] = nd;
                    pq.push({nd, nx * N + ny});
                }
            }
        }
        int best = dist[a][b];
        if (best <= T) printf("YES\n%d\n", T - best);
        else printf("NO\n");
    }
    return 0;
}
