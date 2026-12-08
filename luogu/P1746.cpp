// P1746 离开中山路：n×n 网格 BFS（0 可走、1 阻挡），四方向，每步 1
#include <cstdio>
#include <cstring>
static char g[1000005];
static int dist[1000005];
static int qx[1000005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    char row[1005];
    for (int i = 0; i < n; ++i) {
        scanf("%s", row);
        for (int j = 0; j < n; ++j) g[i * n + j] = row[j];
    }
    int x1, y1, x2, y2;
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
    --x1; --y1; --x2; --y2;
    int s = x1 * n + y1, t = x2 * n + y2;
    memset(dist, -1, sizeof(int) * (size_t)n * n);
    int head = 0, tail = 0;
    if (g[s] == '0') { qx[tail++] = s; dist[s] = 0; }
    const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    while (head < tail) {
        int cur = qx[head++];
        if (cur == t) break;
        int cx = cur / n, cy = cur % n;
        for (int d = 0; d < 4; ++d) {
            int nx = cx + dx[d], ny = cy + dy[d];
            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            int ni = nx * n + ny;
            if (g[ni] != '0' || dist[ni] >= 0) continue;
            dist[ni] = dist[cur] + 1;
            qx[tail++] = ni;
        }
    }
    printf("%d\n", dist[t]);
    return 0;
}
