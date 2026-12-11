/*
 * BZOJ 2140 / Hydro bzoj-P2140 : stable marriage (SCC criterion)
 *
 * Model: 2n vertices (each wife, each husband).  For couple i add arc
 * G_i -> B_i (marriage edge).  For every "used to date" pair (B_i, G_j)
 * with i != j add arc B_i -> G_j.  A perfect matching other than the
 * current one exists on the alternating graph iff that matching's
 * symmetric difference with the current one is a non-empty union of
 * alternating cycles; therefore couple i can be dissolved and everybody
 * re-paired iff the arc G_i -> B_i lies on a directed cycle, i.e. iff
 * G_i and B_i share one SCC.
 *
 * Complexity: O(n + m) time and memory (Tarjan is iterative so that a
 * chain of 8000 vertices cannot overflow the call stack).
 */
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

static const int MAXV = 8005;
static const int MAXE = 24005;

static int head[MAXV], nxt[MAXE], dest[MAXE], ecnt;

static void addArc(int u, int v) {
    dest[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

static int dfn[MAXV], low[MAXV], comp[MAXV], it[MAXV];
static int stk[MAXV], callStk[MAXV];
static char onStk[MAXV];
static int timer, top, csp, ncomp;

static void tarjan(int nv) {
    for (int s = 0; s < nv; ++s) {
        if (dfn[s]) continue;
        dfn[s] = low[s] = ++timer;
        it[s] = head[s];
        stk[top++] = s;
        onStk[s] = 1;
        callStk[csp++] = s;
        while (csp > 0) {
            int u = callStk[csp - 1];
            int e = it[u];
            if (e != -1) {
                it[u] = nxt[e];
                int v = dest[e];
                if (!dfn[v]) {
                    dfn[v] = low[v] = ++timer;
                    it[v] = head[v];
                    stk[top++] = v;
                    onStk[v] = 1;
                    callStk[csp++] = v;
                } else if (onStk[v] && dfn[v] < low[u]) {
                    low[u] = dfn[v];
                }
                continue;
            }
            --csp;
            if (low[u] == dfn[u]) {
                int w;
                do {
                    w = stk[--top];
                    onStk[w] = 0;
                    comp[w] = ncomp;
                } while (w != u);
                ++ncomp;
            }
            if (csp > 0) {
                int p = callStk[csp - 1];
                if (low[u] < low[p]) low[p] = low[u];
            }
        }
    }
}

int main() {
    memset(head, -1, sizeof(head));
    int n;
    if (scanf("%d", &n) != 1) return 0;
    unordered_map<string, int> id;
    id.reserve((size_t)n * 4 + 16);
    vector<int> wife(n), husb(n);
    char a[32], b[32];
    int nv = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%s %s", a, b);
        auto ita = id.find(a);
        if (ita == id.end()) { id[a] = nv; wife[i] = nv++; }
        else wife[i] = ita->second;
        auto itb = id.find(b);
        if (itb == id.end()) { id[b] = nv; husb[i] = nv++; }
        else husb[i] = itb->second;
        addArc(wife[i], husb[i]);
    }
    int m;
    scanf("%d", &m);
    for (int k = 0; k < m; ++k) {
        scanf("%s %s", a, b);
        int g = id[a];
        int h = id[b];
        addArc(h, g);
    }
    tarjan(nv);
    for (int i = 0; i < n; ++i)
        puts(comp[wife[i]] == comp[husb[i]] ? "Unsafe" : "Safe");
    return 0;
}
