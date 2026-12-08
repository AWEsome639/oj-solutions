// P1506 拯救 oibh 总部：从边界上的 '0' 出发洪水填充，没被淹到的 '0' 就是答案
#include <cstdio>
static char g[505][505];
static char vis[505][505];
static int qx[250005], qy[250005];
int main() {
    int x, y;
    if (scanf("%d %d", &x, &y) != 2) return 0;
    for (int i = 0; i < x; ++i) scanf("%s", g[i]);
    int h = 0, t = 0;
    for (int i = 0; i < x; ++i)
        for (int j = 0; j < y; ++j)
            if ((i == 0 || i == x-1 || j == 0 || j == y-1) && g[i][j] == '0' && !vis[i][j]) {
                vis[i][j] = 1; qx[t] = i; qy[t] = j; ++t;
            }
    while (h < t) {
        int cx = qx[h], cy = qy[h]; ++h;
        const int dx[4] = {1,-1,0,0}, dy[4] = {0,0,1,-1};
        for (int k = 0; k < 4; ++k) {
            int nx = cx + dx[k], ny = cy + dy[k];
            if (nx < 0 || nx >= x || ny < 0 || ny >= y) continue;
            if (g[nx][ny] != '0' || vis[nx][ny]) continue;
            vis[nx][ny] = 1; qx[t] = nx; qy[t] = ny; ++t;
        }
    }
    int cnt = 0;
    for (int i = 0; i < x; ++i)
        for (int j = 0; j < y; ++j)
            if (g[i][j] == '0' && !vis[i][j]) ++cnt;
    printf("%d\n", cnt);
    return 0;
}
