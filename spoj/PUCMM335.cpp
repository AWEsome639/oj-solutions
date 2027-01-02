/* PUCMM335 - The Rook and The Rookette
 * 8x8 board, rook shortest path from '$' to '?'. The King statically blocks
 * one empty candidate square to maximise the shortest path. Danny takes the
 * shortest route. Answer = max over valid candidates of BFS distance.
 */
#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;

static char grid[8][9];
static int sx, sy, tx, ty;
static int dx[4] = {-1, 1, 0, 0};
static int dy[4] = {0, 0, -1, 1};

static int bfs(int bx, int by) {
    int dist[8][8];
    memset(dist, -1, sizeof(dist));
    queue<int> q;
    dist[sx][sy] = 0;
    q.push(sx * 8 + sy);
    while (!q.empty()) {
        int c = q.front(); q.pop();
        int x = c / 8, y = c % 8;
        if (x == tx && y == ty) return dist[x][y];
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= 8 || ny < 0 || ny >= 8) continue;
            if (grid[nx][ny] == '#') continue;
            if (nx == bx && ny == by) continue;
            if (dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[x][y] + 1;
            q.push(nx * 8 + ny);
        }
    }
    return dist[tx][ty];
}

int main() {
    for (int i = 0; i < 8; i++) {
        scanf("%s", grid[i]);
        for (int j = 0; j < 8; j++) {
            if (grid[i][j] == '$') { sx = i; sy = j; }
            if (grid[i][j] == '?') { tx = i; ty = j; }
        }
    }
    int N;
    scanf("%d", &N);
    int cx[10], cy[10];
    for (int k = 0; k < N; k++) scanf("%d %d", &cx[k], &cy[k]);

    int ans = bfs(-1, -1);
    for (int k = 0; k < N; k++) {
        if (grid[cx[k]][cy[k]] == '#') continue;
        int d = bfs(cx[k], cy[k]);
        if (d >= 0 && d > ans) ans = d;
    }
    printf("%d\n", ans);
    return 0;
}
