#include <bits/stdc++.h>
using namespace std;

int N, M;
int a[55][55];
int dist[55][55][4];

// directions: 0 = East, 1 = South, 2 = West, 3 = North
const int dr[4] = {0, 1, 0, -1};
const int dc[4] = {1, 0, -1, 0};

// The ball has diameter 1.6, so its center always covers a 2x2 block of cells.
// State (r, c) means the top-left cell of that block, using 1-based indices.
bool ok(int r, int c) {
    if (r < 1 || c < 1 || r + 1 > N || c + 1 > M) return false;
    return a[r][c] == 0 && a[r][c + 1] == 0 && a[r + 1][c] == 0 && a[r + 1][c + 1] == 0;
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= M; j++)
            scanf("%d", &a[i][j]);

    int sr, sc, tr, tc;
    char ch;
    scanf("%d %d %d %d %c", &sr, &sc, &tr, &tc, &ch);

    int sd = 0;
    if (ch == 'E') sd = 0;
    else if (ch == 'S') sd = 1;
    else if (ch == 'W') sd = 2;
    else sd = 3;

    if (!ok(sr, sc) || !ok(tr, tc)) {
        printf("-1\n");
        return 0;
    }
    if (sr == tr && sc == tc) {
        printf("0\n");
        return 0;
    }

    memset(dist, -1, sizeof(dist));
    dist[sr][sc][sd] = 0;

    queue<array<int, 3> > q;
    q.push({sr, sc, sd});

    while (!q.empty()) {
        array<int, 3> cur = q.front();
        q.pop();
        int r = cur[0], c = cur[1], d = cur[2];
        int nd = dist[r][c][d] + 1;

        // Turn left or right, one second each.
        for (int t = 1; t <= 3; t += 2) {
            int dd = (d + t) % 4;
            if (dist[r][c][dd] == -1) {
                dist[r][c][dd] = nd;
                q.push({r, c, dd});
            }
        }

        // Creep / Walk / Run: 1, 2 or 3 steps forward, all costing one second.
        for (int k = 1; k <= 3; k++) {
            int nr = r + dr[d] * k;
            int nc = c + dc[d] * k;
            if (!ok(nr, nc)) break;  // blocked here, longer moves are impossible too
            if (dist[nr][nc][d] == -1) {
                dist[nr][nc][d] = nd;
                q.push({nr, nc, d});
            }
        }
    }

    int ans = -1;
    for (int d = 0; d < 4; d++) {
        int v = dist[tr][tc][d];
        if (v != -1 && (ans == -1 || v < ans)) ans = v;
    }
    printf("%d\n", ans);
    return 0;
}
