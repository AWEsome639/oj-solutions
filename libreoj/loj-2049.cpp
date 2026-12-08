// LOJ 2049 「HNOI2016」网络
// 每条请求 = 树上路径 (a,b) + 重要度 w；询问点 x：在所有路径不含 x 的活跃请求中取最大 w。
// 做法：把请求按 w 升序排成位置，权值线段树每个节点维护其区间内所有活跃请求路径的“交”，
//       询问时在树上二分（从高权值侧走），用 O(1) LCA + 路径交引理判定 x 是否仍被全部覆盖。
// 路径交引理：路径 (a,b)、(c,d) 的交 = 四个跨 LCA 中最深两点 x,y 构成的路径（验证 x,y 同时在两条路径上）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static int n, m;
static vector<int> eadj, estart;
static vector<int> dep, tin, tout, parn;
static vector<int> euler, efirst;
static vector<int> lg2;
static vector<vector<int>> tb;

static int readInt() {
    int c = getchar_unlocked();
    while (c != '-' && (c < '0' || c > '9')) { if (c == EOF) return 0; c = getchar_unlocked(); }
    int sign = 1;
    if (c == '-') { sign = -1; c = getchar_unlocked(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return x * sign;
}
static inline bool isAnc(int u, int v) { return tin[u] <= tin[v] && tout[v] <= tout[u]; }
static inline int lca(int u, int v) {
    int l = efirst[u], r = efirst[v];
    if (l > r) { int t = l; l = r; r = t; }
    int k = lg2[r - l + 1];
    int i1 = tb[k][l], i2 = tb[k][r - (1 << k) + 1];
    return dep[euler[i1]] < dep[euler[i2]] ? euler[i1] : euler[i2];
}
static const char ST_UNIV = 0, ST_EMPTY = 1, ST_PATH = 2;
struct PT { int u, v, l; char st; };
static inline bool onPathL(int z, const PT& P) {
    if (!isAnc(P.l, z)) return false;
    return isAnc(z, P.u) || isAnc(z, P.v);
}
static inline PT mergeP(const PT& A, const PT& B) {
    if (A.st == ST_UNIV) return B;
    if (B.st == ST_UNIV) return A;
    if (A.st == ST_EMPTY || B.st == ST_EMPTY) return PT{0, 0, 0, ST_EMPTY};
    int c[4];
    c[0] = lca(A.u, B.u); c[1] = lca(A.u, B.v);
    c[2] = lca(A.v, B.u); c[3] = lca(A.v, B.v);
    int x = c[0], y = c[1];
    if (dep[y] > dep[x]) { int t = x; x = y; y = t; }
    for (int i = 2; i < 4; i++) {
        if (dep[c[i]] > dep[x]) { y = x; x = c[i]; }
        else if (dep[c[i]] > dep[y]) { y = c[i]; }
    }
    if (onPathL(x, A) && onPathL(x, B) && onPathL(y, A) && onPathL(y, B))
        return PT{x, y, lca(x, y), ST_PATH};
    return PT{0, 0, 0, ST_EMPTY};
}
static inline bool containsX(const PT& A, int x) {
    if (A.st == ST_UNIV) return true;
    if (A.st == ST_EMPTY) return false;
    return onPathL(x, A);
}

int main() {
    n = readInt(); m = readInt();
    if (n <= 0) return 0;
    {
        vector<int> deg(n + 1, 0);
        int E = 2 * (n - 1);
        vector<int> A(E), B(E);
        for (int i = 0; i < n - 1; i++) {
            int u = readInt(), v = readInt();
            A[2 * i] = u; B[2 * i] = v; A[2 * i + 1] = v; B[2 * i + 1] = u;
            deg[u]++; deg[v]++;
        }
        estart.assign(n + 2, 0);
        for (int i = 1; i <= n; i++) estart[i + 1] = estart[i] + deg[i];
        eadj.assign(E, 0);
        vector<int> cur(estart.begin(), estart.end());
        for (int i = 0; i < E; i++) eadj[cur[A[i]]++] = B[i];
    }
    dep.assign(n + 1, 0); tin.assign(n + 1, 0); tout.assign(n + 1, 0); parn.assign(n + 1, 0);
    efirst.assign(n + 1, 0);
    euler.reserve(2 * n);
    {
        vector<int> it(estart.begin(), estart.end());
        vector<int> stk;
        int timer = 0;
        stk.push_back(1); parn[1] = 0;
        tin[1] = timer++; euler.push_back(1); efirst[1] = 0;
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u] < estart[u + 1]) {
                int v = eadj[it[u]++];
                if (v == parn[u]) continue;
                parn[v] = u; dep[v] = dep[u] + 1;
                tin[v] = timer++; euler.push_back(v); efirst[v] = (int)euler.size() - 1;
                stk.push_back(v);
            } else {
                tout[u] = timer;
                stk.pop_back();
                if (!stk.empty()) euler.push_back(stk.back());
            }
        }
    }
    int L = (int)euler.size();
    lg2.assign(L + 1, 0);
    for (int i = 2; i <= L; i++) lg2[i] = lg2[i / 2] + 1;
    int LOG = lg2[L] + 1;
    tb.assign(LOG, vector<int>(L));
    for (int i = 0; i < L; i++) tb[0][i] = i;
    for (int k = 1; k < LOG; k++) {
        int len = 1 << (k - 1);
        for (int i = 0; i + (1 << k) <= L; i++) {
            int a = tb[k - 1][i], b = tb[k - 1][i + len];
            tb[k][i] = dep[euler[a]] <= dep[euler[b]] ? a : b;
        }
    }
    struct Ev { int type; int a, b, v; int t; };
    vector<Ev> evs(m);
    for (int i = 0; i < m; i++) {
        Ev e; e.a = e.b = e.v = e.t = 0;
        e.type = readInt();
        if (e.type == 0) { e.a = readInt(); e.b = readInt(); e.v = readInt(); }
        else if (e.type == 1) { e.t = readInt(); }
        else { e.a = readInt(); }
        evs[i] = e;
    }
    vector<int> reqEv;
    for (int i = 0; i < m; i++) if (evs[i].type == 0) reqEv.push_back(i);
    int P = (int)reqEv.size();
    vector<int> posOfReq(P), wOfPos(P + 1, 0);
    {
        vector<int> ord(P);
        for (int i = 0; i < P; i++) ord[i] = i;
        sort(ord.begin(), ord.end(), [&](int a, int b) { return evs[reqEv[a]].v < evs[reqEv[b]].v; });
        for (int r = 0; r < P; r++) {
            posOfReq[ord[r]] = r + 1;
            wOfPos[r + 1] = evs[reqEv[ord[r]]].v;
        }
    }
    vector<int> evToReq(m, -1);
    {
        int rid = 0;
        for (int i = 0; i < m; i++) if (evs[i].type == 0) evToReq[i] = rid++;
    }
    int size = 1;
    while (size < P) size <<= 1;
    vector<PT> seg(2 * size, PT{0, 0, 0, ST_UNIV});
    vector<char> reqActive(P, 0);
    auto update = [&](int pos) {
        int node = size + pos - 1;
        while (node > 1) {
            node >>= 1;
            seg[node] = mergeP(seg[2 * node], seg[2 * node + 1]);
        }
    };
    int active = 0;
    for (int i = 0; i < m; i++) {
        Ev& e = evs[i];
        if (e.type == 0) {
            int rid = evToReq[i];
            int pos = posOfReq[rid];
            seg[size + pos - 1] = PT{e.a, e.b, lca(e.a, e.b), ST_PATH};
            update(pos);
            if (!reqActive[rid]) { reqActive[rid] = 1; active++; }
        } else if (e.type == 1) {
            int ev = e.t - 1;
            int rid = evToReq[ev];
            if (rid >= 0 && reqActive[rid]) {
                int pos = posOfReq[rid];
                reqActive[rid] = 0;
                seg[size + pos - 1] = PT{0, 0, 0, ST_UNIV};
                update(pos);
                active--;
            }
        } else {
            int x = e.a;
            if (active <= 0 || P == 0) { printf("-1\n"); continue; }
            PT A{0, 0, 0, ST_UNIV};
            int node = 1;
            while (node < size) {
                int R = 2 * node + 1;
                PT B = mergeP(A, seg[R]);
                if (B.st == ST_EMPTY) { node = R; }
                else if (B.st == ST_UNIV) { A = B; node = 2 * node; }
                else {
                    if (containsX(B, x)) { A = B; node = 2 * node; }
                    else node = R;
                }
            }
            int pos = node - size + 1;
            if (pos > P || seg[node].st == ST_UNIV) { printf("-1\n"); continue; }
            PT B = mergeP(A, seg[node]);
            if (B.st == ST_EMPTY || !containsX(B, x)) printf("%d\n", wOfPos[pos]);
            else printf("-1\n");
        }
    }
    return 0;
}
