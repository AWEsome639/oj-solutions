// P1536 村村通：多组数据，每组给 n 个城镇与 m 条边
// 最少还需建的道路数 = 连通块数 - 1（并查集）
// 输入以单独一行 0 结束
#include <cstdio>
static int fa[1005];
static int find(int x) { while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; } return x; }
int main() {
    while (true) {
        int n;
        if (scanf("%d", &n) != 1) break;
        if (n == 0) break;
        int m;
        scanf("%d", &m);
        for (int i = 1; i <= n; ++i) fa[i] = i;
        int merged = 0;
        for (int i = 0; i < m; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            int ra = find(a), rb = find(b);
            if (ra != rb) { fa[ra] = rb; ++merged; }
        }
        printf("%d\n", n - 1 - merged);
    }
    return 0;
}
