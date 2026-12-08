// UOJ #371 【UR #17】滑稽树下你和我
// 完整胞腔模型（二维胞腔复形 T x T 上的可行性连通）：
//   0-胞腔 (u,v)      : 两点都在结点    权 w0=d(u,v)
//   1-胞腔 (u,E)/(E,u): 一点在结点、另一点在边 E 内部  权 w1=d(u,seg E)
// 可行性集在每个胞腔内是凸的（dist^2 对参数是凸二次型 => 水平集凸），故：
//   0-胞腔 <-> 1-胞腔：E 含另一端点即可，阈值 = d(u,q)（因 w1 <= d(u,q)）
//   2-胞腔 E1 x E2 的 4 个边界 1-胞腔 ({p1},E2),({p2},E2),(E1,{q1}),(E1,{q2})：
//     区域同时触及的两条边必可由线段连通 => 两两阈值 = max(两者权)（"某点停边内部、另点沿树走/同时动"）
// 目标：任意 (叶子,叶子) 0-胞腔（允许同叶子、允许两点重合）。
// 答案 = (stx,sty) 到目标的最小瓶颈；按权升序激活 + 并查集（等价 Kruskal）。
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static int n, stx, sty, m;
static double px[1005], py[1005];
static int eu[1005], ev[1005], deg[1005];
static int head[1005], nxt[2005], to[2005];
static vector<double> w0, w1;
struct Item { float w; unsigned id; };   // 排序键用 float（仅定序；答案按 double 精确重取）
static vector<int> par;
static vector<unsigned char> act, gflag;

static int find(int x) {
    int r = x;
    while (par[r] >= 0) r = par[r];
    while (x != r) { int p = par[x]; par[x] = r; x = p; }
    return r;
}
static inline void uni(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (par[a] > par[b]) { int t = a; a = b; b = t; }
    par[a] += par[b]; par[b] = a;
    gflag[a] = (unsigned char)(gflag[a] | gflag[b]);
}

static inline int id0f(int u, int v) { return u < v ? u * n + v : v * n + u; }
static size_t N0v, N1v;
// 按 node id 取精确（double）权值，避免 float 键带来的 ~6e-8 相对误差进入答案
static double exactW(unsigned id) {
    if (id < N0v) return w0[(size_t)id];
    if (id < N0v + N1v) { size_t t = id - N0v; return w1[t]; }
    size_t t = id - N0v - N1v; return w1[(size_t)(t % n) * m + (size_t)(t / n)];
}

int main() {
    if (scanf("%d %d %d", &n, &stx, &sty) != 3) abort();
    if (n < 3 || n > 1000) abort();
    if (stx < 1 || stx > n || sty < 1 || sty > n) abort();
    --stx; --sty;
    for (int i = 0; i < n; i++) { long long x, y; if (scanf("%lld %lld", &x, &y) != 2) abort(); px[i] = (double)x; py[i] = (double)y; }
    memset(head, -1, sizeof(head));
    m = n - 1;
    int ec = 0;
    for (int i = 0; i < m; i++) {
        int a, b; if (scanf("%d %d", &a, &b) != 2) abort(); --a; --b;
        eu[i] = a; ev[i] = b; deg[a]++; deg[b]++;
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
    }
    const size_t N0 = (size_t)n * n, N1 = (size_t)n * m;
    const size_t TOT = N0 + 2 * N1;
    N0v = N0; N1v = N1;
    w0.assign(N0, 0.0); w1.assign(N1, 0.0);
    for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) {
        double dx = px[u] - px[v], dy = py[u] - py[v];
        w0[(size_t)u * n + v] = sqrt(dx * dx + dy * dy);
    }
    for (int E = 0; E < m; E++) {
        double ax = px[eu[E]], ay = py[eu[E]], bx = px[ev[E]], by = py[ev[E]];
        double dx = bx - ax, dy = by - ay, L2 = dx * dx + dy * dy;
        for (int u = 0; u < n; u++) {
            double t = ((px[u] - ax) * dx + (py[u] - ay) * dy) / L2;
            if (t < 0) t = 0; else if (t > 1) t = 1;
            double xx = ax + t * dx - px[u], yy = ay + t * dy - py[u];
            w1[(size_t)u * m + E] = sqrt(xx * xx + yy * yy);
        }
    }
    // 建排序表
    vector<Item> items; items.reserve(TOT);
    {
        vector<Item> &tmp = items;
        for (int u = 0; u < n; u++) for (int v = u; v < n; v++)
            tmp.push_back(Item{ (float)w0[(size_t)u * n + v], (unsigned)(u * n + v) });
        for (int u = 0; u < n; u++) for (int E = 0; E < m; E++)
            tmp.push_back(Item{ (float)w1[(size_t)u * m + E], (unsigned)(N0 + u * m + E) });
        for (int E = 0; E < m; E++) for (int u = 0; u < n; u++)
            tmp.push_back(Item{ (float)w1[(size_t)u * m + E], (unsigned)(N0 + N1 + (size_t)E * n + u) });
    }
    sort(items.begin(), items.end(), [](const Item &a, const Item &b) { return a.w < b.w; });

    par.assign(TOT, -1); act.assign(TOT, 0); gflag.assign(TOT, 0);
    const int startId = id0f(stx, sty);
    double ans = -1.0;
    for (size_t oi = 0; oi < items.size(); oi++) {
        unsigned id = items[oi].id;
        act[id] = 1;
        if (id < N0) {
            int u = (int)(id / n), v = (int)(id % n);           // u<=v
            if (deg[u] == 1 && deg[v] == 1) gflag[id] = 1;
            for (int e = head[v]; e != -1; e = nxt[e]) {        // ({u},E), E 含 v
                int j = (int)(N0 + (size_t)u * m + (e >> 1));   // 边的编号 = e>>1
                if (act[j]) uni((int)id, j);
            }
            for (int e = head[u]; e != -1; e = nxt[e]) {        // (E,{v}), E 含 u
                int E = (e >> 1);
                int j = (int)(N0 + N1 + (size_t)E * n + v);
                if (act[j]) uni((int)id, j);
            }
        } else if (id < N0 + N1) {
            size_t t = id - N0; int u = (int)(t / m), E = (int)(t % m);
            int q1 = eu[E], q2 = ev[E];
            int a = id0f(u, q1), b = id0f(u, q2);
            if (act[a]) uni((int)id, a);
            if (act[b]) uni((int)id, b);
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int up = to[e], E1 = (e >> 1);
                int j1 = (int)(N0 + (size_t)up * m + E);               // 另一侧 ({u'},E)
                if (act[j1]) uni((int)id, j1);
                int j2 = (int)(N0 + N1 + (size_t)E1 * n + q1);         // 对角 (E1,{q1})
                if (act[j2]) uni((int)id, j2);
                int j3 = (int)(N0 + N1 + (size_t)E1 * n + q2);
                if (act[j3]) uni((int)id, j3);
            }
        } else {
            size_t t = id - N0 - N1; int E = (int)(t / n), u = (int)(t % n);
            int q1 = eu[E], q2 = ev[E];
            int a = id0f(q1, u), b = id0f(q2, u);
            if (act[a]) uni((int)id, a);
            if (act[b]) uni((int)id, b);
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int up = to[e], E1 = (e >> 1);
                int j1 = (int)(N0 + N1 + (size_t)E * n + up);          // 另一侧 (E,{u'})
                if (act[j1]) uni((int)id, j1);
                // 对角：2-胞腔 (E1,E) 的四个成员 ({q1},E1),({q2},E1),(E,{u}),(E,{u'})
                int k1 = (int)(N0 + (size_t)q1 * m + E1);
                if (act[k1]) uni((int)id, k1);
                int k2 = (int)(N0 + (size_t)q2 * m + E1);
                if (act[k2]) uni((int)id, k2);
            }
        }
        int r = find(startId);
        if (gflag[r]) { ans = exactW(id); break; }
    }
    if (ans < 0) abort();
    printf("%.10f\n", ans);
    return 0;
}
