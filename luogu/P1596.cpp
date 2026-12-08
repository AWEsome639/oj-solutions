// [USACO10OCT] Lake Counting S：八连通水塘计数（DFS 洪水填充）
#include <cstdio>
static char g[105][105];
static int N, M;
static const int dx[8]={1,1,1,0,0,-1,-1,-1}, dy[8]={1,0,-1,1,-1,1,0,-1};
static void dfs(int x, int y) {
    g[x][y] = '.';
    for (int k = 0; k < 8; ++k) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
        if (g[nx][ny] == 'W') dfs(nx, ny);
    }
}
int main() {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    for (int i = 0; i < N; ++i) scanf("%s", g[i]);
    int cnt = 0;
    for (int i = 0; i < N; ++i) for (int j = 0; j < M; ++j)
        if (g[i][j] == 'W') { ++cnt; dfs(i, j); }
    printf("%d\n", cnt);
    return 0;
}
