// UOJ #675 【NOI2021】庆典
// Model:
//   The given property (x=>z, y=>z  =>  x=>y or y=>x) means every vertex's
//   ancestor set is a chain, i.e. the SCC condensation is a rooted tree T
//   (reachability = ancestor relation).  Answer for a query = |{v : s=>v, v=>t}|
//   in the graph augmented by the k<=2 temporary edges.
//   A = reachable(s)   = union of <=k+1 subtrees of T (closure: if a_i in A add subtree(b_i))
//   B = co-reachable(t) = union of <=k+1 root-paths of T (closure: if b_i in B add path(a_i))
//   |A & B| : subtrees made pairwise disjoint, root-paths made pairwise non-contained,
//   then inclusion-exclusion on the chain side (<=3 chains -> <=7 terms), weighted by SCC size.
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 300005;
static const int MAXM = 600005;
static const int LOGN = 20;

// ---------- fast input ----------
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return 0;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

// ---------- fast output ----------
static char obuf[1 << 20];
static int opos = 0;
static inline void flushOut() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }
static inline void outNL() { if (opos > (1 << 20) - 2) flushOut(); obuf[opos++] = '\n'; }
static inline void outInt(long long x) {
    if (opos > (1 << 20) - 32) flushOut();
    if (x == 0) { obuf[opos++] = '0'; return; }
    char t[24]; int l = 0;
    if (x < 0) { obuf[opos++] = '-'; x = -x; }
    while (x) { t[l++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (l) obuf[opos++] = t[--l];
}

// ---------- graph storage (CSR) ----------
static int n, m, q, k;
static int eu[MAXM], ev[MAXM];
static int gStart[MAXN], rStart[MAXN];
static int gTo[MAXM], rTo[MAXM];
static int curG[MAXN], curR[MAXN];

static int order_[MAXN], comp[MAXN], csz[MAXN];
static char vis[MAXN];
static int stk[MAXN], stkE[MAXN];

// condensation tree
static int cntIn[MAXN], inStart[MAXN], predFrom[MAXM];
static int par[MAXN], dep[MAXN];
static int cntCh[MAXN], chStart[MAXN + 2], childList[MAXN];
static int tin[MAXN], tout[MAXN], preSum[MAXN];
static int up[LOGN][MAXN];

static inline int isAnc(int a, int b) { return tin[a] <= tin[b] && tin[b] < tout[a]; }

static inline int lcaOf(int a, int b) {
    if (dep[a] < dep[b]) { int t = a; a = b; b = t; }
    int d = dep[a] - dep[b];
    for (int j = 0; d; j++, d >>= 1) if (d & 1) a = up[j][a];
    if (a == b) return a;
    for (int j = LOGN - 1; j >= 0; j--)
        if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
    return up[0][a];
}

int main() {
    n = readInt(); m = readInt(); q = readInt(); k = readInt();
    if (n < 1 || n > 300000 || m < 0 || m > 600000 || q < 0 || q > 300000 || k < 0 || k > 2) abort();

    for (int i = 0; i < n; i++) curG[i] = curR[i] = 0;
    for (int i = 0; i < m; i++) {
        int u = readInt() - 1, v = readInt() - 1;
        if (u < 0 || u >= n || v < 0 || v >= n) abort();
        eu[i] = u; ev[i] = v; curG[u]++; curR[v]++;
    }
    gStart[0] = 0; rStart[0] = 0;
    for (int i = 0; i < n; i++) { gStart[i + 1] = gStart[i] + curG[i]; rStart[i + 1] = rStart[i] + curR[i]; }
    for (int i = 0; i < n; i++) { curG[i] = gStart[i]; curR[i] = rStart[i]; }
    for (int i = 0; i < m; i++) { gTo[curG[eu[i]]++] = ev[i]; rTo[curR[ev[i]]++] = eu[i]; }

    // ---------- Kosaraju SCC (iterative) ----------
    memset(vis, 0, (size_t)n);
    int ordN = 0, top = 0;
    for (int s = 0; s < n; s++) {
        if (vis[s]) continue;
        vis[s] = 1; stk[0] = s; stkE[0] = gStart[s]; top = 1;
        while (top > 0) {
            int v = stk[top - 1];
            int e = stkE[top - 1];
            if (e < gStart[v + 1]) {
                stkE[top - 1] = e + 1;
                int u = gTo[e];
                if (!vis[u]) { vis[u] = 1; stk[top] = u; stkE[top] = gStart[u]; top++; }
            } else {
                order_[ordN++] = v;
                top--;
            }
        }
    }

    memset(comp, 0xff, (size_t)n * sizeof(int));
    int C = 0;
    for (int idx = n - 1; idx >= 0; idx--) {
        int s = order_[idx];
        if (comp[s] != -1) continue;
        comp[s] = C;
        stk[0] = s; top = 1;
        int cnt = 0;
        while (top > 0) {
            int v = stk[--top];
            cnt++;
            for (int e = rStart[v]; e < rStart[v + 1]; e++) {
                int u = rTo[e];
                if (comp[u] == -1) { comp[u] = C; stk[top++] = u; }
            }
        }
        csz[C] = cnt;
        C++;
    }

    // ---------- build tree: parent = deepest condensation predecessor ----------
    for (int c = 0; c < C; c++) cntIn[c] = 0;
    for (int i = 0; i < m; i++) {
        int cu = comp[eu[i]], cv = comp[ev[i]];
        if (cu != cv) cntIn[cv]++;
    }
    inStart[0] = 0;
    for (int c = 0; c < C; c++) inStart[c + 1] = inStart[c] + cntIn[c];
    for (int c = 0; c < C; c++) cntIn[c] = inStart[c];
    for (int i = 0; i < m; i++) {
        int cu = comp[eu[i]], cv = comp[ev[i]];
        if (cu != cv) predFrom[cntIn[cv]++] = cu;
    }
    for (int c = 0; c < C; c++) {
        par[c] = -1; dep[c] = 0;
        int best = -1, bd = -1;
        for (int e = inStart[c]; e < inStart[c + 1]; e++) {
            int p = predFrom[e];
            if (dep[p] > bd) { bd = dep[p]; best = p; }
        }
        if (best >= 0) { par[c] = best; dep[c] = bd + 1; }
    }
    // virtual root (weight 0) so that a forest / invalid input still cannot crash
    int root = C;
    csz[root] = 0; dep[root] = 0; par[root] = root; preSum[root] = 0;
    for (int c = 0; c < C; c++) if (par[c] < 0) par[c] = root;

    for (int c = 0; c <= C; c++) cntCh[c] = 0;
    for (int c = 0; c < C; c++) cntCh[par[c]]++;
    chStart[0] = 0;
    for (int c = 0; c <= C; c++) chStart[c + 1] = chStart[c] + cntCh[c];
    for (int c = 0; c <= C; c++) cntCh[c] = chStart[c];
    for (int c = 0; c < C; c++) childList[cntCh[par[c]]++] = c;

    // ---------- Euler tour over the tree (preorder), root = virtual root ----------
    int timer = 0;
    tin[root] = timer++;
    stk[0] = root; stkE[0] = 0; top = 1;
    while (top > 0) {
        int v = stk[top - 1];
        int e = stkE[top - 1];
        if (chStart[v] + e < chStart[v + 1]) {
            int u = childList[chStart[v] + e];
            stkE[top - 1] = e + 1;
            tin[u] = timer++;
            dep[u] = dep[v] + 1;
            preSum[u] = preSum[v] + csz[u];
            stk[top] = u; stkE[top] = 0; top++;
        } else {
            tout[v] = timer;
            top--;
        }
    }

    // ---------- binary lifting ----------
    for (int c = 0; c <= C; c++) up[0][c] = par[c];
    for (int j = 1; j < LOGN; j++)
        for (int c = 0; c <= C; c++) up[j][c] = up[j - 1][up[j - 1][c]];

    // ---------- answer queries ----------
    for (int qi = 0; qi < q; qi++) {
        int s = readInt() - 1, t = readInt() - 1;
        if (s < 0 || s >= n || t < 0 || t >= n) abort();
        int cs = comp[s], ct = comp[t];
        int ca[2], cb[2];
        for (int i = 0; i < k; i++) {
            int a = readInt() - 1, b = readInt() - 1;
            if (a < 0 || a >= n || b < 0 || b >= n) abort();
            ca[i] = comp[a]; cb[i] = comp[b];
        }

        int X[4]; int nx0 = 0; X[nx0++] = cs;
        int usedA[2] = {0, 0};
        int changed = 1;
        while (changed) {
            changed = 0;
            for (int i = 0; i < k; i++) if (!usedA[i]) {
                for (int j = 0; j < nx0; j++) {
                    if (isAnc(X[j], ca[i])) {
                        usedA[i] = 1; X[nx0++] = cb[i]; changed = 1; break;
                    }
                }
            }
        }

        int Y[4]; int ny0 = 0; Y[ny0++] = ct;
        int usedB[2] = {0, 0};
        changed = 1;
        while (changed) {
            changed = 0;
            for (int i = 0; i < k; i++) if (!usedB[i]) {
                for (int j = 0; j < ny0; j++) {
                    if (isAnc(cb[i], Y[j])) {
                        usedB[i] = 1; Y[ny0++] = ca[i]; changed = 1; break;
                    }
                }
            }
        }

        int X2[4], nx = 0;
        for (int i = 0; i < nx0; i++) {
            int red = 0;
            for (int j = 0; j < nx0; j++) if (i != j) {
                if (X[j] == X[i]) { if (j < i) red = 1; }
                else if (isAnc(X[j], X[i])) red = 1;
            }
            if (!red) X2[nx++] = X[i];
        }
        int Y2[4], ny = 0;
        for (int i = 0; i < ny0; i++) {
            int red = 0;
            for (int j = 0; j < ny0; j++) if (i != j) {
                if (Y[j] == Y[i]) { if (j < i) red = 1; }
                else if (isAnc(Y[i], Y[j])) red = 1;   // chain(Y[i]) subset of chain(Y[j])
            }
            if (!red) Y2[ny++] = Y[i];
        }

        long long ans = 0;
        if (nx && ny) {
            int lm[8];
            int lim = 1 << ny;
            for (int mask = 1; mask < lim; mask++) {
                int low = __builtin_ctz(mask);
                int rest = mask & (mask - 1);
                lm[mask] = rest ? lcaOf(lm[rest], Y2[low]) : Y2[low];
            }
            for (int i = 0; i < nx; i++) {
                int x = X2[i], p = par[x];
                for (int mask = 1; mask < lim; mask++) {
                    int l = lm[mask];
                    if (isAnc(x, l)) {
                        int term = preSum[l] - preSum[p];
                        if (__builtin_popcount(mask) & 1) ans += term; else ans -= term;
                    }
                }
            }
        }
        outInt(ans); outNL();
    }
    flushOut();
    return 0;
}
