// LOJ-2594 「NOIP2010」关押罪犯
// 题意：N 名罪犯分进两座监狱，M 对怨气值 c 的犯人若同监则产生影响力 c 的冲突；
//       求「最大冲突影响力」的最小可能值，无冲突输出 0。N <= 20000, M <= 100000。
// 做法：怨气值从大到小排序，贪心 + 敌人并查集：每对 (a,b) 若已在同一集合则当前 c
//       就是答案（无法再分开，且更小的边不影响最大值）；否则把 a 与 b 的敌人合并、
//       b 与 a 的敌人合并，并记下 enemy[a]=b, enemy[b]=a。
#include <cstdio>
#include <cstdlib>
#include <algorithm>

static const int MAXN = 20005;
static const int MAXM = 100005;

struct Edge {
    int a, b, c;
    bool operator<(const Edge &o) const { return c > o.c; }  // 降序
};

static Edge e[MAXM];
static int parent[MAXN], enemyOf[MAXN];

static int findRoot(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

static inline void unite(int x, int y) {
    int rx = findRoot(x), ry = findRoot(y);
    if (rx != ry) parent[rx] = ry;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) scanf("%d %d %d", &e[i].a, &e[i].b, &e[i].c);
    for (int i = 1; i <= n; i++) { parent[i] = i; enemyOf[i] = 0; }
    std::sort(e, e + m);
    int ans = 0;
    for (int i = 0; i < m; i++) {
        int a = e[i].a, b = e[i].b, c = e[i].c;
        if (findRoot(a) == findRoot(b)) { ans = c; break; }
        // a 与 b 的敌人同监，b 与 a 的敌人同监
        if (enemyOf[b] != 0) unite(a, enemyOf[b]);
        if (enemyOf[a] != 0) unite(b, enemyOf[a]);
        if (enemyOf[a] == 0) enemyOf[a] = b;
        if (enemyOf[b] == 0) enemyOf[b] = a;
    }
    printf("%d\n", ans);
    return 0;
}
