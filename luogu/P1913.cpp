// P1913 L 国的战斗之伞兵
// 每个格子恰好一条出边 ⇒ 函数图。求能到达 'o' 的格子数。
// 记忆化迭代 DFS：color 0未知 / 1成功 / 2失败 / 3在当前路径上
#include <cstdio>
static char g[1000005];
static char color[1000005];
static int path[1000005];
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%s", g + (long long)i * m);
    for (int i = 0; i < n * m; ++i) if (g[i] == 'o') color[i] = 1;
    for (int s = 0; s < n * m; ++s) {
        if (color[s]) continue;
        int pc = 0, cur = s, result;
        while (1) {
            if (cur < 0) { result = 2; break; }
            char c = color[cur];
            if (c == 1) { result = 1; break; }
            if (c == 2 || c == 3) { result = 2; break; }
            color[cur] = 3; path[pc++] = cur;
            int x = cur / m, y = cur % m;
            char d = g[cur];
            int ni, nj;
            if (d == 'u') { ni = x - 1; nj = y; }
            else if (d == 'd') { ni = x + 1; nj = y; }
            else if (d == 'l') { ni = x; nj = y - 1; }
            else { ni = x; nj = y + 1; }
            if (ni < 0 || ni >= n || nj < 0 || nj >= m) cur = -1;
            else cur = ni * m + nj;
        }
        for (int t = 0; t < pc; ++t) color[path[t]] = (char)result;
    }
    int ans = 0;
    for (int i = 0; i < n * m; ++i) if (color[i] == 1) ++ans;
    printf("%d\n", ans);
    return 0;
}
