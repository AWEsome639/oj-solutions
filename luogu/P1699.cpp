// P1699 Bucket Brigade B：10×10 方格，求从 L 到 B 的最短路径上「.」格的数量
// 等价于 BFS 最短路步数 − 1（起点 L 与终点 B 本身不占牛）
#include <cstdio>
#include <queue>
#include <cstring>
using namespace std;
static char g[12][12];
static int dist_[12][12];
int main() {
    for (int i = 0; i < 10; ++i) scanf("%s", g[i]);
    int sx = -1, sy = -1, tx = -1, ty = -1;
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j) {
            if (g[i][j] == 'L') { sx = i; sy = j; }
            if (g[i][j] == 'B') { tx = i; ty = j; }
        }
    memset(dist_, -1, sizeof(dist_));
    queue<pair<int,int>> q;
    q.push(make_pair(sx, sy)); dist_[sx][sy] = 0;
    const int dx[4] = {1,-1,0,0}, dy[4] = {0,0,1,-1};
    while (!q.empty()) {
        int x = q.front().first, y = q.front().second; q.pop();
        if (x == tx && y == ty) break;
        for (int k = 0; k < 4; ++k) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= 10 || ny < 0 || ny >= 10) continue;
            if (g[nx][ny] == 'R' || dist_[nx][ny] >= 0) continue;
            dist_[nx][ny] = dist_[x][y] + 1;
            q.push(make_pair(nx, ny));
        }
    }
    printf("%d\n", dist_[tx][ty] - 1);
    return 0;
}
