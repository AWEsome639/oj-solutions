// P1657 选书：x 个人各喜欢 2 本书，求「每人一本且书不重复」的方案数
// x ≤ 20 ⇒ DFS 回溯，每人试两本
#include <cstdio>
static int a[25], b[25];
static int used[25];
static int x, total = 0;
static void dfs(int i) {
    if (i == x) { ++total; return; }
    if (!used[a[i]]) { used[a[i]] = 1; dfs(i + 1); used[a[i]] = 0; }
    if (b[i] != a[i] && !used[b[i]]) { used[b[i]] = 1; dfs(i + 1); used[b[i]] = 0; }
}
int main() {
    if (scanf("%d", &x) != 1) return 0;
    if (x == 0) { printf("0\n"); return 0; }
    for (int i = 0; i < x; ++i) scanf("%d %d", &a[i], &b[i]);
    dfs(0);
    printf("%d\n", total);
    return 0;
}
