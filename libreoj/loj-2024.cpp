// LOJ 2024 「JLOI/SHOI2016」侦查守卫
// 树形 DP，O(n*d)。
// 状态（相对子树根 u）:
//   C[s] (s=-1..d): 子树内所有关键点都已被子树内守卫覆盖；最近守卫距离 u 为 d-s
//                   (s=-1 表示没有距离 <=d 的守卫)；reach = s 即能向上/向兄弟覆盖 s 层
//   U[t] (t=0..d): 子树内有未覆盖关键点，最深距 u 为 t；此时子树内守卫的 reach 都 < t，
//                   由「将来覆盖 t 的那个守卫已能覆盖一切更浅的点」可证这些守卫可丢弃
// 合并子节点时把子状态平移一层，再用前缀 min 把 O(d^2) 的合并降到 O(d)。
#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
typedef long long ll;
static const int INF = 1000000000;

static int n, d, S;
static int *dp;
static int *adjHead, *adjTo, *adjNxt, adjCnt;
static int *par, *order;
static vector<char> isKey;
static vector<int> wgt;

static inline int &Cf(int *base, int s) { return base[s + 1]; }
static inline int &Uf(int *base, int t) { return base[d + 2 + t]; }

int main() {
    static char buf[1 << 24];
    int bl = (int)fread(buf, 1, sizeof(buf), stdin), bp = 0;
    auto rd = [&]() {
        while (bp < bl && (buf[bp] < '0' || buf[bp] > '9') && buf[bp] != '-') bp++;
        int sg = 1;
        if (bp < bl && buf[bp] == '-') { sg = -1; bp++; }
        int x = 0;
        while (bp < bl && buf[bp] >= '0' && buf[bp] <= '9') { x = x * 10 + (buf[bp] - '0'); bp++; }
        return x * sg;
    };
    n = rd(); d = rd();
    wgt.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) wgt[i] = rd();
    isKey.assign(n + 1, 0);
    int m = rd();
    for (int i = 0; i < m; i++) { int x = rd(); isKey[x] = 1; }
    // 邻接表
    adjCnt = 0;
    adjHead = new int[n + 2];
    adjTo = new int[2 * n + 4];
    adjNxt = new int[2 * n + 4];
    for (int i = 0; i <= n; i++) adjHead[i] = -1;
    for (int i = 0; i < n - 1; i++) {
        int u = rd(), v = rd();
        adjTo[adjCnt] = v; adjNxt[adjCnt] = adjHead[u]; adjHead[u] = adjCnt++;
        adjTo[adjCnt] = u; adjNxt[adjCnt] = adjHead[v]; adjHead[v] = adjCnt++;
    }
    // 迭代 DFS 求父子与逆序
    par = new int[n + 2];
    order = new int[n + 2];
    int cnt = 0;
    {
        static int stk[1 << 20];
        int top = 0;
        par[1] = 0;
        stk[top++] = 1;
        while (top) {
            int u = stk[--top];
            order[cnt++] = u;
            for (int e = adjHead[u]; e != -1; e = adjNxt[e]) {
                int v = adjTo[e];
                if (v != par[u]) { par[v] = u; stk[top++] = v; }
            }
        }
    }
    S = (d + 2) + (d + 1);
    size_t total = (size_t)(n + 2) * S;
    dp = new int[total];
    for (size_t i = 0; i < total; i++) dp[i] = INF;

    int bufC1[64], bufU1[64], bufC2[64], bufU2[64];
    static int preAC[64], preAU[64], preBC[64], preBU[64];

    for (int oi = n - 1; oi >= 0; oi--) {
        int u = order[oi];
        int *pp = dp + (size_t)u * S;
        // 初始化
        for (int s = -1; s <= d; s++) Cf(pp, s) = INF;
        for (int t = 0; t <= d; t++) Uf(pp, t) = INF;
        if (isKey[u]) Uf(pp, 0) = 0; else Cf(pp, -1) = 0;
        if (wgt[u] < Cf(pp, d)) Cf(pp, d) = wgt[u];
        // 合并子节点
        for (int e = adjHead[u]; e != -1; e = adjNxt[e]) {
            int v = adjTo[e];
            if (v == par[u]) continue;
            int *cp = dp + (size_t)v * S;
            for (int k = -1; k <= d; k++) {
                int &bc = bufC1[k + 1];
                if (k == -1) bc = (Cf(cp, -1) < Cf(cp, 0)) ? Cf(cp, -1) : Cf(cp, 0);
                else if (k + 1 <= d) bc = Cf(cp, k + 1);
                else bc = INF;
            }
            bufU1[0] = INF;
            for (int t = 1; t <= d; t++) bufU1[t] = Uf(cp, t - 1);
            // 前缀 min
            preAC[0] = Cf(pp, -1);
            for (int i = 1; i <= d + 1; i++) { int v2 = Cf(pp, i - 1); preAC[i] = (preAC[i - 1] < v2) ? preAC[i - 1] : v2; }
            preBC[0] = bufC1[0];
            for (int i = 1; i <= d + 1; i++) { preBC[i] = (preBC[i - 1] < bufC1[i]) ? preBC[i - 1] : bufC1[i]; }
            preAU[0] = Uf(pp, 0);
            for (int i = 1; i <= d; i++) { preAU[i] = (preAU[i - 1] < Uf(pp, i)) ? preAU[i - 1] : Uf(pp, i); }
            preBU[0] = bufU1[0];
            for (int i = 1; i <= d; i++) { preBU[i] = (preBU[i - 1] < bufU1[i]) ? preBU[i - 1] : bufU1[i]; }
            // 新状态
            for (int k = -1; k <= d; k++) {
                int kk = k + 1, best = INF;
                int a = Cf(pp, k), b = bufC1[kk];
                if (a < INF) {
                    int t = preBC[kk];
                    if (t < INF && a + t < best) best = a + t;         // C+C, s'<=k
                    if (k >= 0) {
                        int t2 = preBU[k];
                        if (t2 < INF && a + t2 < best) best = a + t2;  // C+U, t<=k
                    }
                }
                if (b < INF) {
                    int t = (kk > 0) ? preAC[kk - 1] : INF;
                    if (t < INF && b + t < best) best = b + t;         // C+C, s<k
                    if (k >= 0) {
                        int t2 = preAU[k];
                        if (t2 < INF && b + t2 < best) best = b + t2;  // U+C, t<=k
                    }
                }
                bufC2[kk] = best;
            }
            for (int t = 0; t <= d; t++) {
                int best = INF;
                int a = Uf(pp, t), b = bufU1[t];
                int c1 = preAC[t];  // s <= t-1
                if (b < INF && c1 < INF && b + c1 < best) best = b + c1;
                int c2 = preBC[t];
                if (a < INF && c2 < INF && a + c2 < best) best = a + c2;
                if (a < INF && preBU[t] < INF && a + preBU[t] < best) best = a + preBU[t];
                if (b < INF && preAU[t] < INF && b + preAU[t] < best) best = b + preAU[t];
                bufU2[t] = best;
            }
            for (int k = -1; k <= d; k++) Cf(pp, k) = bufC2[k + 1];
            for (int t = 0; t <= d; t++) Uf(pp, t) = bufU2[t];
        }
    }
    int *rootp = dp + (size_t)1 * S;
    int ans = INF;
    for (int s = -1; s <= d; s++) if (Cf(rootp, s) < ans) ans = Cf(rootp, s);
    printf("%d\n", ans);
    return 0;
}
