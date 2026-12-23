#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int w, h;
    while (cin >> w >> h) {
        if (w == 0 && h == 0) break;

        vector<string> g(h);
        for (int i = 0; i < h; ++i) cin >> g[i];

        int sr = 0, sc = 0, dr = 0, dc = 0;
        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                if (g[i][j] == 'S') { sr = i; sc = j; }
                else if (g[i][j] == 'D') { dr = i; dc = j; }
            }
        }

        const int INF = 1000000000;
        vector<vector<int> > dist(h, vector<int>(w, INF));
        typedef pair<int, pair<int, int> > Node; // (time, (row, col))
        priority_queue<Node, vector<Node>, greater<Node> > pq;

        dist[sr][sc] = 0;
        pq.push(make_pair(0, make_pair(sr, sc)));

        const int dr4[4] = {1, -1, 0, 0};
        const int dc4[4] = {0, 0, 1, -1};

        while (!pq.empty()) {
            Node cur = pq.top();
            pq.pop();
            int d = cur.first;
            int r = cur.second.first;
            int c = cur.second.second;
            if (d != dist[r][c]) continue;

            for (int k = 0; k < 4; ++k) {
                int nr = r + dr4[k];
                int nc = c + dc4[k];
                if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
                if (g[nr][nc] == 'X') continue;

                // Cost of entering a square: digit value; S and D cost nothing.
                char ch = g[nr][nc];
                int step = (ch >= '1' && ch <= '9') ? (ch - '0') : 0;

                if (d + step < dist[nr][nc]) {
                    dist[nr][nc] = d + step;
                    pq.push(make_pair(dist[nr][nc], make_pair(nr, nc)));
                }
            }
        }

        cout << dist[dr][dc] << "\n";
    }
    return 0;
}
