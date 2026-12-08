// P1605 迷宫：N,M ≤ 5 ⇒ DFS 数「每格最多经过一次」的路径条数
#include <cstdio>
static int n, m, t, sx, sy, fx, fy;
static int blk[7][7], vis[7][7];
static long long cnt = 0;
static void dfs(int x, int y) {
    if (x == fx && y == fy) { ++cnt; return; }
    const int dx[4] = {1,-1,0,0}, dy[4] = {0,0,1,-1};
    for (int k = 0; k < 4; ++k) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx < 1 || nx > n || ny < 1 || ny > m) continue;
        if (blk[nx][ny] || vis[nx][ny]) continue;
        vis[nx][ny] = 1;
        dfs(nx, ny);
        vis[nx][ny] = 0;
    }
}
int main() {
    if (scanf("%d %d %d", &n, &m, &t) != 3) return 0;
    scanf("%d %d %d %d", &sx, &sy, &fx, &fy);
    for (int i = 0; i < t; ++i) { int a, b; scanf("%d %d", &a, &b); blk[a][b] = 1; }
    vis[sx][sy] = 1;
    dfs(sx, sy);
    printf("%lld\n", cnt);
    return 0;
}
