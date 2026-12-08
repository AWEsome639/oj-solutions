// UOJ #438 【NOIP2018】赛道修建
// 二分答案 L + 自底向上贪心配对：长 L 的赛道尽量多
#include <cstdio>
#include <algorithm>

static const int MAXN = 50005;

static int n, m;
static int head[MAXN], nxtE[MAXN * 2], toE[MAXN * 2], wtE[MAXN * 2], ecnt;
static int par[MAXN], parW[MAXN], order[MAXN], ordN;
static int leftLen[MAXN];              // 每个点向上传的最长未闭合链
static int pool[MAXN * 2];             // 每个点收集的 (儿子 leftLen + 边权)
static int fset[MAXN * 2];             // 并查集：找下一个未使用的下标
static int chainCnt;                   // 当前 L 下凑出的链数

static void addEdge(int u, int v, int w) {
    ++ecnt;
    toE[ecnt] = v;
    wtE[ecnt] = w;
    nxtE[ecnt] = head[u];
    head[u] = ecnt;
}

static int findNext(int x) {
    int r = x;
    while (fset[r] != r) r = fset[r];
    while (fset[x] != r) {
        int y = fset[x];
        fset[x] = r;
        x = y;
    }
    return r;
}

// 是否存在把树剖成 >= m 条、每条长度 >= L 的边不相交链
static bool feasible(int L) {
    chainCnt = 0;
    int pos = 0;
    for (int idx = ordN - 1; idx >= 0; --idx) {
        int u = order[idx];
        int base = pos, k = 0;
        for (int e = head[u]; e; e = nxtE[e]) {
            int v = toE[e];
            if (par[v] == u) {
                pool[pos++] = leftLen[v] + wtE[e];
                ++k;
            }
        }
        if (k == 0) {                     // 叶子
            leftLen[u] = 0;
            continue;
        }
        std::sort(pool + base, pool + base + k);
        for (int j = base; j <= base + k; ++j) fset[j] = j;
        int best = 0;                     // 能上传的最长剩余链
        int i = base;
        while (i < base + k) {
            int v = pool[i];
            if (v >= L) {                 // 单独成链最优（再配对只会浪费一条）
                ++chainCnt;
                fset[i] = i + 1;
                i = findNext(i + 1);
                continue;
            }
            // 找最小的未用配对者 a[j] >= L - v（尽量保留大的当上传链）
            int need = L - v;
            int p = static_cast<int>(
                std::lower_bound(pool + i + 1, pool + base + k, need) - pool);
            int j = findNext(p);
            if (j >= base + k) {
                if (v > best) best = v;
                i = findNext(i + 1);
            } else {
                ++chainCnt;
                fset[j] = j + 1;
                fset[i] = i + 1;
                i = findNext(i + 1);
            }
        }
        leftLen[u] = best;
    }
    return chainCnt >= m;
}

int main() {
    if (std::scanf("%d %d", &n, &m) != 2) return 0;
    long long totalW = 0;
    for (int i = 1; i < n; ++i) {
        int a, b, l;
        if (std::scanf("%d %d %d", &a, &b, &l) != 3) return 0;
        addEdge(a, b, l);
        addEdge(b, a, l);
        totalW += l;
    }

    static int stk[MAXN];
    int sp = 0;
    par[1] = 0;
    parW[1] = 0;
    stk[sp++] = 1;
    ordN = 0;
    while (sp > 0) {                      // 手工栈建拓扑序（防 5e4 递归爆栈）
        int u = stk[--sp];
        order[ordN++] = u;
        for (int e = head[u]; e; e = nxtE[e]) {
            int v = toE[e];
            if (v == par[u]) continue;
            par[v] = u;
            parW[v] = wtE[e];
            stk[sp++] = v;
        }
    }

    int lo = 0, hi = static_cast<int>(totalW / m);   // 上界：总长/m
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    std::printf("%d\n", lo);
    return 0;
}
