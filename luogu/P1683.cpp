// P1683 入门：从 @ 出发 4-连通能走到的安全砖块数（含起点）
#include <cstdio>
static char g[25][25];
static int vis[25][25];
static int W, H, cnt = 0;
static void dfs(int x, int y) {
    if (x < 0 || x >= H || y < 0 || y >= W) return;
    if (vis[x][y] || g[x][y] == '#') return;
    vis[x][y] = 1; ++cnt;
    dfs(x+1, y); dfs(x-1, y); dfs(x, y+1); dfs(x, y-1);
}
int main() {
    if (scanf("%d %d", &W, &H) != 2) return 0;
    int sx = 0, sy = 0;
    for (int i = 0; i < H; ++i) {
        scanf("%s", g[i]);
        for (int j = 0; j < W; ++j) if (g[i][j] == '@') { sx = i; sy = j; }
    }
    dfs(sx, sy);
    printf("%d\n", cnt);
    return 0;
}
