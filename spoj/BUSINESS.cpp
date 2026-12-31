#include <bits/stdc++.h>
using namespace std;

/* Mining Your Own Business.
 * One shaft is compulsory for every biconnected block that owns exactly one
 * articulation vertex (the shaft can sit on any of its non-cut vertices, so it
 * multiplies the ways by blockSize-1).  Blocks with two or more articulation
 * vertices are already reachable through other blocks.  When the whole graph is
 * biconnected (no articulation vertex at all) two shafts are needed and the
 * placement count is C(V,2). */

static const int MAXV = 200005;
static const int MAXE = 400005;

static int head[MAXV], nxt[2 * MAXE], too[2 * MAXE], ecnt;
static int dfn[MAXV], low[MAXV], pe[MAXV], itp[MAXV], par[MAXV], cntCh[MAXV];
static char isCut[MAXV];
static int mark[MAXV], stamp;
static int estack[2 * MAXE], etop;
static int vstack[MAXV], vtop;
static int blk[MAXV];
static int timer, cutCount;
static long long ways;
static int shafts;

static void addEdge(int u, int v) {
    too[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

/* one iterative tarjan; when wantBlocks is true the blocks are popped from the
 * edge stack and scored (isCut must already be final in that case). */
static void dfs(const int maxv, bool wantBlocks) {
    for (int s = 0; s <= maxv; s++) {
        if (head[s] == -1 || dfn[s]) continue;
        vtop = 0;
        dfn[s] = low[s] = ++timer;
        par[s] = -1; cntCh[s] = 0; itp[s] = head[s];
        vstack[vtop++] = s;
        while (vtop > 0) {
            int v = vstack[vtop - 1];
            int e = itp[v];
            if (e != -1) {
                itp[v] = nxt[e];
                int w = too[e];
                if (pe[v] != -1 && e == (pe[v] ^ 1)) continue;
                if (!dfn[w]) {
                    pe[w] = e; par[w] = v; cntCh[v]++;
                    if (wantBlocks) estack[etop++] = e;
                    dfn[w] = low[w] = ++timer;
                    itp[w] = head[w];
                    vstack[vtop++] = w;
                } else if (dfn[w] < dfn[v]) {
                    if (wantBlocks) estack[etop++] = e;
                    if (dfn[w] < low[v]) low[v] = dfn[w];
                }
            } else {
                vtop--;
                if (vtop == 0) {
                    if (cntCh[v] >= 2 && !isCut[v]) { isCut[v] = 1; cutCount++; }
                    continue;
                }
                int p = vstack[vtop - 1];
                if (low[v] < low[p]) low[p] = low[v];
                if (low[v] >= dfn[p]) {
                    if (!isCut[p] && par[p] != -1) { isCut[p] = 1; cutCount++; }
                    if (wantBlocks) {
                        stamp++;
                        int bs = 0, cuts = 0, bn = 0;
                        while (etop > 0) {
                            int ee = estack[--etop];
                            int x = too[ee], y = too[ee ^ 1];
                            if (mark[x] != stamp) { mark[x] = stamp; blk[bn++] = x; bs++; }
                            if (mark[y] != stamp) { mark[y] = stamp; blk[bn++] = y; bs++; }
                            if (ee == pe[v]) break;
                        }
                        for (int t = 0; t < bn; t++) if (isCut[blk[t]]) cuts++;
                        if (cuts == 1) { shafts++; ways *= (long long)(bs - 1); }
                    }
                }
            }
        }
    }
}

int main() {
    int M, tc = 0;
    static int ea[MAXE], eb[MAXE];
    while (scanf("%d", &M) == 1) {
        if (M == 0) break;
        tc++;
        int maxv = 0;
        for (int i = 0; i < M; i++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) return 0;
            ea[i] = a; eb[i] = b;
            if (a > maxv) maxv = a;
            if (b > maxv) maxv = b;
        }
        for (int i = 0; i <= maxv; i++) {
            head[i] = -1; dfn[i] = 0; low[i] = 0; pe[i] = -1;
            par[i] = -1; cntCh[i] = 0; isCut[i] = 0; mark[i] = 0;
        }
        ecnt = 0;
        for (int i = 0; i < M; i++) { addEdge(ea[i], eb[i]); addEdge(eb[i], ea[i]); }

        timer = 0; cutCount = 0; etop = 0; stamp = 0; ways = 1; shafts = 0;
        dfs(maxv, false);                /* pass 1: articulation vertices only */
        for (int i = 0; i <= maxv; i++) { dfn[i] = 0; low[i] = 0; pe[i] = -1; itp[i] = 0; }
        timer = 0;
        dfs(maxv, true);                 /* pass 2: score every block */

        if (cutCount == 0) {
            int used = 0;
            for (int i = 0; i <= maxv; i++) if (head[i] != -1) used++;
            shafts = 2;
            ways = (long long)used * (used - 1) / 2;
        }
        printf("Case %d: %d %lld\n", tc, shafts, ways);
    }
    return 0;
}
