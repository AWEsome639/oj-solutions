// UOJ #628 【统一省选2021 A/B卷】宝石
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int NMAX = 200005;
static const int CMAX = 50005;
static const int LOGN = 19;
static const int LOGC = 17;

static int n, m, c;
static int posInP[CMAX];
static int idxOf[NMAX];
static int dep[NMAX], par_[NMAX];
static int anc[LOGN][NMAX];
static int gArr[NMAX], hArr[NMAX];
static int Gt[LOGC][NMAX], Ht[LOGC][NMAX];
static int lenD[NMAX], topD[NMAX], near1[NMAX];
static int head[NMAX], enxt[2 * NMAX], eto[2 * NMAX], ecnt;
static int stkTop[CMAX];
static int prevTop[NMAX];
static int qn, qs[NMAX], qt[NMAX], qDep[NMAX], qa[NMAX], qans[NMAX];
static int qhead[NMAX], qnxt[NMAX];
static int dfsS[2 * NMAX + 10];

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int readInt() {
    int x = 0;
    for (;;) {
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return -1;
        }
        char ch = ibuf[ipos++];
        if (ch >= '0' && ch <= '9') { x = ch - '0'; break; }
    }
    for (;;) {
        if (ipos == ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) break;
        }
        char ch = ibuf[ipos++];
        if (ch < '0' || ch > '9') break;
        x = x * 10 + (ch - '0');
    }
    return x;
}

static inline void addEdge(int u, int v) {
    eto[ecnt] = v; enxt[ecnt] = head[u]; head[u] = ecnt++;
}

int main() {
    n = readInt(); m = readInt(); c = readInt();
    for (int i = 1; i <= c; i++) {
        int p = readInt();
        posInP[p] = i;
    }
    for (int i = 1; i <= n; i++) {
        int w = readInt();
        idxOf[i] = posInP[w];
    }
    memset(head, -1, sizeof(int) * (n + 1));
    ecnt = 0;
    for (int i = 1; i < n; i++) {
        int u = readInt(), v = readInt();
        addEdge(u, v); addEdge(v, u);
    }

    // ---- DFS 1: par/dep/anc, up-chain g (idx+1), down-chain h (idx-1), near1
    int sp = 0;
    par_[1] = 0; dep[1] = 1;
    dfsS[sp++] = 1;
    while (sp > 0) {
        int v = dfsS[--sp];
        if (v > 0) {
            int u = v;
            anc[0][u] = par_[u];
            for (int j = 1; j < LOGN; j++) anc[j][u] = anc[j - 1][anc[j - 1][u]];
            int i = idxOf[u];
            if (i) {
                gArr[u] = (i + 1 <= c) ? stkTop[i + 1] : 0;
                hArr[u] = (i >= 2) ? stkTop[i - 1] : 0;
                lenD[u] = 1 + (hArr[u] ? lenD[hArr[u]] : 0);
                topD[u] = hArr[u] ? topD[hArr[u]] : u;
                prevTop[u] = stkTop[i];
                stkTop[i] = u;
            } else {
                gArr[u] = hArr[u] = lenD[u] = topD[u] = 0;
                prevTop[u] = -1;
            }
            near1[u] = (i == 1) ? u : near1[par_[u]];
            dfsS[sp++] = -u;
            for (int e = head[u]; e != -1; e = enxt[e]) {
                int x = eto[e];
                if (x != par_[u]) { par_[x] = u; dep[x] = dep[u] + 1; dfsS[sp++] = x; }
            }
        } else {
            int u = -v;
            if (idxOf[u]) stkTop[idxOf[u]] = prevTop[u];
        }
    }

    // ---- doubling tables for both chains
    for (int u = 1; u <= n; u++) { Gt[0][u] = gArr[u]; Ht[0][u] = hArr[u]; }
    for (int j = 1; j < LOGC; j++)
        for (int u = 1; u <= n; u++) {
            Gt[j][u] = Gt[j - 1][Gt[j - 1][u]];
            Ht[j][u] = Ht[j - 1][Ht[j - 1][u]];
        }

    // ---- queries: read, lca, up-part count a
    qn = readInt();
    memset(qhead, -1, sizeof(int) * (n + 1));
    for (int qi = 0; qi < qn; qi++) {
        int s = readInt(), t = readInt();
        qs[qi] = s; qt[qi] = t;
        qnxt[qi] = qhead[t]; qhead[t] = qi;
    }
    for (int qi = 0; qi < qn; qi++) {
        int x = qs[qi], y = qt[qi];
        if (dep[x] < dep[y]) { int tmp = x; x = y; y = tmp; }
        int df = dep[x] - dep[y];
        for (int j = 0; j < LOGN; j++) if ((df >> j) & 1) x = anc[j][x];
        if (x != y) {
            for (int j = LOGN - 1; j >= 0; j--)
                if (anc[j][x] != anc[j][y]) { x = anc[j][x]; y = anc[j][y]; }
            x = par_[x];
        }
        int D = dep[x];
        qDep[qi] = D;
        int a = 0;
        int z = near1[qs[qi]];
        if (z && dep[z] >= D) {
            a = 1;
            int cur = z;
            for (int j = LOGC - 1; j >= 0; j--) {
                int nx = Gt[j][cur];
                if (nx && dep[nx] >= D) { cur = nx; a += 1 << j; }
            }
        }
        qa[qi] = a;
    }

    // ---- DFS 2: answer down part at node t using per-index path stack
    memset(stkTop, 0, sizeof(int) * (c + 2));
    sp = 0;
    dfsS[sp++] = 1;
    while (sp > 0) {
        int v = dfsS[--sp];
        if (v > 0) {
            int u = v;
            int i = idxOf[u];
            if (i) { prevTop[u] = stkTop[i]; stkTop[i] = u; }
            for (int qi = qhead[u]; qi != -1; qi = qnxt[qi]) {
                int a = qa[qi], D = qDep[qi], best = a;
                if (a < c) {
                    int L = a + 1, R = c;
                    while (L <= R) {
                        int mid = (L + R) >> 1;
                        int y = stkTop[mid];
                        bool ok = false;
                        if (y && dep[y] > D) {
                            int need = mid - a;
                            if (dep[topD[y]] > D) ok = (lenD[y] >= need);
                            else {
                                int cnt = 1, cur = y;
                                for (int j = LOGC - 1; j >= 0; j--) {
                                    int nx = Ht[j][cur];
                                    if (nx && dep[nx] > D) { cur = nx; cnt += 1 << j; }
                                }
                                ok = (cnt >= need);
                            }
                        }
                        if (ok) { best = mid; L = mid + 1; } else R = mid - 1;
                    }
                }
                qans[qi] = best;
            }
            dfsS[sp++] = -u;
            for (int e = head[u]; e != -1; e = enxt[e]) {
                int x = eto[e];
                if (x != par_[u]) dfsS[sp++] = x;
            }
        } else {
            int u = -v;
            if (idxOf[u]) stkTop[idxOf[u]] = prevTop[u];
        }
    }

    char obuf[1 << 22];
    int opos = 0;
    for (int qi = 0; qi < qn; qi++) {
        int x = qans[qi];
        char tmp[12]; int tl = 0;
        if (x == 0) tmp[tl++] = '0';
        while (x > 0) { tmp[tl++] = (char)('0' + x % 10); x /= 10; }
        while (tl > 0) obuf[opos++] = tmp[--tl];
        obuf[opos++] = '\n';
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
