#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int MAXM = 50005;

int n, m;

/* ---------- tree ---------- */
int adjHead[MAXN], adjNxt[MAXN << 1], adjTo[MAXN << 1], adjCnt;
void addArc(int u, int v) {
    adjTo[adjCnt] = v; adjNxt[adjCnt] = adjHead[u]; adjHead[u] = adjCnt++;
}

int tin_[MAXN], tout_[MAXN], euler[MAXN << 1], etot;
int par_[MAXN], dep_[MAXN], up_[MAXN][17];

void buildDfs() {
    static int it_[MAXN], stk[MAXN];
    int st = 0;
    stk[st++] = 1;
    par_[1] = 1;
    dep_[1] = 0;
    tin_[1] = etot; euler[etot++] = 1;
    it_[1] = adjHead[1];
    while (st > 0) {
        int u = stk[st - 1];
        int e = it_[u];
        if (e != -1) {
            it_[u] = adjNxt[e];
            int v = adjTo[e];
            if (v == par_[u]) continue;
            par_[v] = u;
            dep_[v] = dep_[u] + 1;
            tin_[v] = etot; euler[etot++] = v;
            it_[v] = adjHead[v];
            stk[st++] = v;
        } else {
            tout_[u] = etot; euler[etot++] = u;
            --st;
        }
    }
}

void buildLca() {
    for (int i = 1; i <= n; i++) up_[i][0] = par_[i];
    for (int k = 1; k < 17; k++)
        for (int i = 1; i <= n; i++)
            up_[i][k] = up_[up_[i][k - 1]][k - 1];
}

int lca_(int u, int v) {
    if (dep_[u] < dep_[v]) swap(u, v);
    int d = dep_[u] - dep_[v];
    for (int k = 16; k >= 0; k--)
        if ((d >> k) & 1) u = up_[u][k];
    if (u == v) return u;
    for (int k = 16; k >= 0; k--)
        if (up_[u][k] != up_[v][k]) { u = up_[u][k]; v = up_[v][k]; }
    return par_[u];
}

/* ---------- mex over value domain 0..n ---------- */
int cntKeys[MAXN], blkKeys[MAXN >> 6], bsKeys, nbKeys;

/* ---------- mo with time ---------- */
struct Query { int l, r, t, id, extra; } qs[MAXM];
int qn;
struct Mod { int u, oldv, newv; } mods[MAXM];
int mn;

int a0[MAXN];     /* initial values            */
int curVal[MAXN]; /* value of node at cur time */
int inSet[MAXN];  /* node currently counted    */
int ans_[MAXM];

inline void addNode(int u) {
    int v = curVal[u];
    if (v <= n) {
        if (cntKeys[v] == 0) ++blkKeys[v / bsKeys];
        ++cntKeys[v];
    }
}
inline void removeNode(int u) {
    int v = curVal[u];
    if (v <= n) {
        --cntKeys[v];
        if (cntKeys[v] == 0) --blkKeys[v / bsKeys];
    }
}
inline void togglePos(int p) {
    int u = euler[p];
    if (inSet[u]) { removeNode(u); inSet[u] = 0; }
    else          { addNode(u);    inSet[u] = 1; }
}

int getMex() {
    for (int b = 0; b < nbKeys; b++) {
        int lo = b * bsKeys;
        int hi = lo + bsKeys; if (hi > n + 1) hi = n + 1;
        if (blkKeys[b] < hi - lo) {
            for (int v = lo; v < hi; v++)
                if (cntKeys[v] == 0) return v;
        }
    }
    return n + 1;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a0[i]);
    adjCnt = 0;
    for (int i = 1; i <= n; i++) adjHead[i] = -1;
    for (int i = 1; i < n; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        addArc(u, v); addArc(v, u);
    }
    buildDfs();
    buildLca();

    bsKeys = (int)sqrt((double)(n + 1)) + 1;
    nbKeys = (n + 1 + bsKeys - 1) / bsKeys;

    for (int i = 1; i <= n; i++) curVal[i] = a0[i];

    for (int i = 0; i < m; i++) {
        int op, u, v;
        if (scanf("%d %d %d", &op, &u, &v) != 3) return 0;
        if (op == 0) {
            mods[mn].u = u;
            mods[mn].oldv = curVal[u];
            mods[mn].newv = v;
            ++mn;
            curVal[u] = v;
        } else {
            int x = u, y = v;
            if (tin_[x] > tin_[y]) swap(x, y);
            int w = lca_(x, y);
            int l, r, extra;
            if (w == x) { l = tin_[x]; r = tin_[y]; extra = -1; }
            else        { l = tout_[x]; r = tin_[y]; extra = w; }
            qs[qn].l = l; qs[qn].r = r; qs[qn].t = mn;
            qs[qn].id = qn; qs[qn].extra = extra;
            ++qn;
        }
    }
    /* restore time-0 values */
    for (int i = 1; i <= n; i++) curVal[i] = a0[i];

    if (qn > 0) {
        int L = 2 * n;
        int B = (int)pow((double)L, 2.0 / 3.0) + 1;
        sort(qs, qs + qn, [B](const Query &a, const Query &b) {
            int ba = a.l / B, bb = b.l / B;
            if (ba != bb) return ba < bb;
            int ra = a.r / B, rb = b.r / B;
            if (ra != rb) return (ba & 1) ? (ra > rb) : (ra < rb);
            return (ra & 1) ? (a.t > b.t) : (a.t < b.t);
        });

        int curL = 0, curR = -1, curT = 0;
        for (int i = 0; i < qn; i++) {
            while (curT < qs[i].t) {
                int u = mods[curT].u, nv = mods[curT].newv;
                if (inSet[u]) removeNode(u);
                curVal[u] = nv;
                if (inSet[u]) addNode(u);
                ++curT;
            }
            while (curT > qs[i].t) {
                --curT;
                int u = mods[curT].u, ov = mods[curT].oldv;
                if (inSet[u]) removeNode(u);
                curVal[u] = ov;
                if (inSet[u]) addNode(u);
            }
            while (curL > qs[i].l) togglePos(--curL);
            while (curR < qs[i].r) togglePos(++curR);
            while (curL < qs[i].l) togglePos(curL++);
            while (curR > qs[i].r) togglePos(curR--);

            int extra = qs[i].extra;
            if (extra != -1) addNode(extra);
            ans_[qs[i].id] = getMex();
            if (extra != -1) removeNode(extra);
        }
        for (int i = 0; i < qn; i++) printf("%d\n", ans_[i]);
    }
    return 0;
}
