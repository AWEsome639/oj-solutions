// bzoj 4316 (hydro bzoj-P4316) : Xiaopeng's independent set
// luogu P10779  "BZOJ4316 Xiaopeng's independent set"
// Maximum independent set of a cactus: every edge lies in at most one simple cycle.
// Iterative Tarjan BCC + bottom-up DP on the block structure; no recursion, no fread.
#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXN = 50005;
static const int MAXM = 60005;
static const int MAXE = 2 * MAXM;
static const int NEG = -1000000000;

int head[MAXN], nxt[MAXE], to[MAXE], ecnt;
int dfn[MAXN], low[MAXN], timer;
int parEdge[MAXN];   // directed id of the edge used to enter the vertex
int itPos[MAXN];     // adjacency cursor
int dp0[MAXN], dp1[MAXN];
int estack[MAXE], etop;
int stk[MAXN], sp;
int bev[MAXE];
int ord[MAXN];

static inline void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i <= n; i++) head[i] = -1;
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        addEdge(u, v); addEdge(v, u);
    }
    for (int i = 0; i <= n; i++) { dp0[i] = 0; dp1[i] = 1; }

    long long answer = 0;
    for (int s = 1; s <= n; s++) {
        if (dfn[s]) continue;
        dfn[s] = low[s] = ++timer;
        itPos[s] = head[s];
        parEdge[s] = -1;
        stk[0] = s; sp = 1;
        while (sp > 0) {
            int u = stk[sp - 1];
            int e = itPos[u];
            if (e != -1) {
                itPos[u] = nxt[e];
                if (parEdge[u] != -1 && (e >> 1) == (parEdge[u] >> 1)) continue;
                int v = to[e];
                if (!dfn[v]) {
                    estack[etop++] = e;
                    parEdge[v] = e ^ 1;
                    dfn[v] = low[v] = ++timer;
                    itPos[v] = head[v];
                    stk[sp++] = v;
                } else if (dfn[v] < dfn[u]) {
                    estack[etop++] = e;
                    if (dfn[v] < low[u]) low[u] = dfn[v];
                }
            } else {
                sp--;
                if (sp > 0) {
                    int p = stk[sp - 1];
                    if (low[u] < low[p]) low[p] = low[u];
                    if (low[u] >= dfn[p]) {
                        int target = parEdge[u] >> 1;
                        int k = 0;
                        while (etop > 0) {
                            int ee = estack[--etop];
                            bev[k++] = ee;
                            if ((ee >> 1) == target) break;
                        }
                        if (k == 1) {
                            dp0[p] += max(dp0[u], dp1[u]);
                            dp1[p] += dp0[u];
                        } else {
                            ord[0] = p;
                            for (int i = 1; i < k; i++) {
                                int ee = bev[k - i];
                                int a = to[ee], b = to[ee ^ 1];
                                ord[i] = (a == ord[i - 1]) ? b : a;
                            }
                            // case A: p not taken, path c1..c(k-1) free at both ends
                            int f0 = 0, f1 = NEG;
                            for (int i = 1; i < k; i++) {
                                int nf0 = max(f0, f1) + dp0[ord[i]];
                                int nf1 = f0 + dp1[ord[i]];
                                f0 = nf0; f1 = nf1;
                            }
                            int A = max(f0, f1);
                            // case B: p taken, c1 and c(k-1) blocked: they still
                            // contribute their own subtrees (state "not taken").
                            int g0 = 0, g1 = NEG;
                            for (int i = 2; i <= k - 2; i++) {
                                int ng0 = max(g0, g1) + dp0[ord[i]];
                                int ng1 = g0 + dp1[ord[i]];
                                g0 = ng0; g1 = ng1;
                            }
                            int B = max(g0, g1) + dp0[ord[1]] + dp0[ord[k - 1]];
                            dp0[p] += A;
                            dp1[p] += B;
                        }
                    }
                } else {
                    answer += max(dp0[s], dp1[s]);
                }
            }
        }
        etop = 0;
    }
    printf("%lld\n", answer);
    return 0;
}
