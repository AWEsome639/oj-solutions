// UOJ #441 【NOIP2018】保卫王国
// 最小权点覆盖（树上），每次询问强制两点的状态；倍增 + min-plus 矩阵。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <algorithm>
#include <vector>

using namespace std;
typedef long long ll;

static const int MAXN = 100005;
static const int LOG  = 18;                  // 2^17 = 131072 >= 1e5
static const ll  INF  = 1000000000000000LL;  // 1e15 > 最大可能答案 1e10

static inline ll sadd(ll a, ll b) { return (a >= INF || b >= INF) ? INF : a + b; }

int n, m;
ll pv[MAXN];
int head[MAXN], nxt[2 * MAXN], too[2 * MAXN], ecnt;
int par[MAXN], dep[MAXN], ord[MAXN], ocnt;
int up[LOG][MAXN];
ll mt[LOG][MAXN][4];          // 行主序 2x2 min-plus 矩阵
ll d0[MAXN], d1[MAXN], S1[MAXN], Smin[MAXN];

static inline void addedge(int u, int v) {
    too[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
    too[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

// 结果 = X * Y （min-plus）
static inline void mmul(const ll X[4], const ll Y[4], ll R[4]) {
    R[0] = min(sadd(X[0], Y[0]), sadd(X[1], Y[2]));
    R[1] = min(sadd(X[0], Y[1]), sadd(X[1], Y[3]));
    R[2] = min(sadd(X[2], Y[0]), sadd(X[3], Y[2]));
    R[3] = min(sadd(X[2], Y[1]), sadd(X[3], Y[3]));
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
    int diff = dep[u] - dep[v];
    for (int k = LOG - 1; k >= 0; --k)
        if (diff & (1 << k)) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k)
        if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
}

// 求 depth 为 dep[u]-h 的祖先
int jump(int u, int h) {
    for (int k = LOG - 1; k >= 0; --k)
        if (h & (1 << k)) u = up[k][u];
    return u;
}

// 把向量 v（当前在 cur）一直推到深度 target
void climb(ll v[2], int cur, int target) {
    for (int k = LOG - 1; k >= 0; --k) {
        if (dep[cur] - (1 << k) >= target) {
            const ll *M = mt[k][cur];
            ll r0 = min(sadd(M[0], v[0]), sadd(M[1], v[1]));
            ll r1 = min(sadd(M[2], v[0]), sadd(M[3], v[1]));
            v[0] = r0; v[1] = r1;
            cur = up[k][cur];
        }
    }
}

static char buf[1 << 23];  // 8MB, 输入最大约 5MB
int rd;

static inline ll readInt() {
    while (buf[rd] <= ' ') ++rd;
    bool neg = false;
    if (buf[rd] == '-') { neg = true; ++rd; }
    ll x = 0;
    while (buf[rd] > ' ') { x = x * 10 + (buf[rd] - '0'); ++rd; }
    return neg ? -x : x;
}

int main() {
    int got = (int)fread(buf, 1, sizeof(buf) - 1, stdin);
    buf[got] = 0;
    rd = 0;
    n = (int)readInt();
    m = (int)readInt();
    // type 字符串
    while (buf[rd] <= ' ') ++rd;
    while (buf[rd] > ' ') ++rd;
    for (int i = 1; i <= n; ++i) pv[i] = readInt();

    ecnt = 0;
    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 1; i < n; ++i) {
        int u = (int)readInt(), v = (int)readInt();
        addedge(u, v);
    }

    // 迭代 BFS 建树
    ocnt = 0; ord[ocnt++] = 1; par[1] = 0; dep[1] = 0;
    for (int i = 0; i < ocnt; ++i) {
        int u = ord[i];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = too[e];
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1; ord[ocnt++] = v;
        }
    }

    // 自底向上 DP
    for (int i = n - 1; i >= 0; --i) {
        int u = ord[i];
        ll s1 = 0, sm = 0;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = too[e];
            if (v == par[u]) continue;
            s1 += d1[v];
            sm += min(d0[v], d1[v]);
        }
        S1[u] = s1; Smin[u] = sm;
        d0[u] = s1;
        d1[u] = pv[u] + sm;
    }

    // 倍增表
    for (int v = 1; v <= n; ++v) { up[0][v] = par[v]; mt[0][v][0] = mt[0][v][1] = mt[0][v][2] = mt[0][v][3] = 0; }
    for (int v = 2; v <= n; ++v) {
        int pp = par[v];
        ll A = S1[pp] - d1[v];
        ll B = pv[pp] + Smin[pp] - min(d0[v], d1[v]);
        mt[0][v][0] = INF; mt[0][v][1] = A; mt[0][v][2] = B; mt[0][v][3] = B;
    }
    for (int k = 1; k < LOG; ++k) {
        int pw = 1 << k;
        for (int v = 1; v <= n; ++v) {
            if (dep[v] < pw) { up[k][v] = 0; mt[k][v][0] = mt[k][v][1] = mt[k][v][2] = mt[k][v][3] = 0; continue; }
            up[k][v] = up[k - 1][up[k - 1][v]];
            int mid = up[k - 1][v];       // depth 已 >= 2^(k-1)，mt[k-1][mid] 有定义
            mmul(mt[k - 1][mid], mt[k - 1][v], mt[k][v]);
        }
    }

    for (int qi = 0; qi < m; ++qi) {
        int a = (int)readInt(), x = (int)readInt();
        int b = (int)readInt(), y = (int)readInt();
        int l = lca(a, b);
        bool hasA = false, hasB = false;
        int ca = 0, cb = 0;
        ll vA[2], vB[2];
        if (a != l) {
            hasA = true;
            ca = jump(a, dep[a] - dep[l] - 1);
            vA[0] = x ? INF : d0[a];
            vA[1] = x ? d1[a] : INF;
            climb(vA, a, dep[l] + 1);
        }
        if (b != l) {
            hasB = true;
            cb = jump(b, dep[b] - dep[l] - 1);
            vB[0] = y ? INF : d0[b];
            vB[1] = y ? d1[b] : INF;
            climb(vB, b, dep[l] + 1);
        }
        ll A = S1[l], B = pv[l] + Smin[l];
        if (hasA) { A -= d1[ca]; B -= min(d0[ca], d1[ca]); }
        if (hasB) { A -= d1[cb]; B -= min(d0[cb], d1[cb]); }
        ll l0 = A, l1 = B;
        if (hasA) { l0 = sadd(l0, vA[1]); l1 = sadd(l1, min(vA[0], vA[1])); }
        if (hasB) { l0 = sadd(l0, vB[1]); l1 = sadd(l1, min(vB[0], vB[1])); }
        if (a == l) { if (x == 0) l1 = INF; else l0 = INF; }
        if (b == l) { if (y == 0) l1 = INF; else l0 = INF; }
        ll vec[2] = { l0, l1 };
        climb(vec, l, 0);
        ll ans = min(vec[0], vec[1]);
        if (ans >= INF / 2) puts("-1");
        else printf("%lld\n", ans);
    }
    return 0;
}
