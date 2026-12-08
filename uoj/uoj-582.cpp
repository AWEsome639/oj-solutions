// UOJ #582 【NOIP2020】移球游戏  (SPJ 构造题)
// 分治：solve(l,r) 把颜色区间 [l,r] 的柱子按 mid 分成两类。
// 核心 merge(x,y,mid)：借一根本为空且总空位恰为 m 的空柱 em，
// 把 x 变成某一类的纯柱，同时把"另一类"收集满到旧 em 上，y 成为新的空柱。
// 每次 merge 至多 5m 次操作，每层 n 次、共 O(log n) 层 => 5*m*n*log n <= 6e5 < 820000。
#include <cstdio>
#include <vector>
#include <algorithm>

static const int MAXN = 60;
static const int MAXM = 410;

int n, m, tNow;
int top[MAXN];
int a[MAXN][MAXM];
int em;                       // 当前唯一空柱
std::pair<int, int> ans[820005];
bool impx[MAXM], impy[MAXM];

static inline void moveBall(int x, int y) {
    ans[++tNow] = std::make_pair(x, y);
    a[y][++top[y]] = a[x][top[x]--];
}

// 处理 x、y 两柱：x 处理成纯的"少的一类"，旧 em 收到纯的"多的一类"，y 变成新空柱
static int mergeTwo(int x, int y, int mid) {
    int cx = 0, cy = 0;
    for (int i = 1; i <= m; ++i) {
        impx[i] = (a[x][i] <= mid);
        impy[i] = (a[y][i] <= mid);
    }
    for (int i = 1; i <= m; ++i) {
        cx += impx[i];
        cy += impy[i];
    }
    if (cx + cy > m) {        // 取"少的一类"作为要收集的标签，保证总标签数 <= m
        cx = m - cx;
        cy = m - cy;
        for (int i = 1; i <= m; ++i) {
            impx[i] = !impx[i];
            impy[i] = !impy[i];
        }
    }
    for (int i = 1; i <= m && cx + cy < m; ++i) {   // 补标签到恰好 m 个（只从 x 的非标签球里补）
        if (!impx[i]) {
            impx[i] = true;
            ++cx;
        }
    }
    for (int i = cx; i; --i) moveBall(y, em);            // y 顶 cx 个球暂存
    for (int i = m; i; --i) {                            // 拆 x：标签球给 y，其余给 em
        if (impx[i]) moveBall(x, y);
        else moveBall(x, em);
    }
    for (int i = m - cx; i; --i) moveBall(em, x);        // x 的非标签球回 x
    for (int i = cx; i; --i) moveBall(y, x);             // x 的标签球回 x（压在上面）
    for (int i = cx; i; --i) moveBall(em, y);            // 暂存的 y 顶球回 y
    for (int i = cx; i; --i) moveBall(x, em);            // x 的标签球移到 em
    for (int i = m; i; --i) {                            // 拆 y：标签球给 em，其余给 x
        if (impy[i]) moveBall(y, em);
        else moveBall(y, x);
    }
    int old = em;
    em = y;
    return old;
}

static void solveRange(int l, int r) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    std::vector<int> cols;
    for (int i = 1; i <= n + 1; ++i) {
        if (i == em) continue;
        if (l <= a[i][1] && a[i][1] <= r) cols.push_back(i);
    }
    for (size_t i = 0; i + 1 < cols.size(); ++i) {
        cols[i + 1] = mergeTwo(cols[i], cols[i + 1], mid);
    }
    solveRange(l, mid);
    solveRange(mid + 1, r);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    em = n + 1;
    for (int i = 1; i <= n; ++i) {
        top[i] = m;
        for (int j = 1; j <= m; ++j) scanf("%d", &a[i][j]);
    }
    tNow = 0;
    solveRange(1, n);
    printf("%d\n", tNow);
    for (int i = 1; i <= tNow; ++i) printf("%d %d\n", ans[i].first, ans[i].second);
    return 0;
}
