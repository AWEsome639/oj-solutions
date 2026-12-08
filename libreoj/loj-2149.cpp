// loj-2149 「SCOI2005」繁忙的都市
// 题意：n 个点 m 条带权边的连通无向图，选尽量少的边连通所有点（=n-1 条），
//       并让所选边中最大权值尽量小。输出边数与最大权值。
// 做法：Kruskal 最小生成树，答案 = n-1 与 MST 中最大边权。
#include <cstdio>
#include <algorithm>
using namespace std;

static int n, m;
static int fa[305];

struct Edge {
    int u, v, c;
    bool operator<(const Edge &o) const { return c < o.c; }
} e[100005];

int find(int x) {
    while (fa[x] != x) {
        fa[x] = fa[fa[x]];
        x = fa[x];
    }
    return x;
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; i++) scanf("%d %d %d", &e[i].u, &e[i].v, &e[i].c);
    sort(e, e + m);
    for (int i = 1; i <= n; i++) fa[i] = i;
    int cnt = 0, maxc = 0;
    for (int i = 0; i < m && cnt < n - 1; i++) {
        int ru = find(e[i].u), rv = find(e[i].v);
        if (ru != rv) {
            fa[ru] = rv;
            cnt++;
            maxc = e[i].c;
        }
    }
    printf("%d %d\n", n - 1, maxc);
    return 0;
}
