// LOJ #2192 (API id 2192, displayId 2192) "SHOI2014" Probability Charger
// ---------------------------------------------------------------------------
// Model
//   The n components together with the n-1 wires form a tree (the statement
//   says the wires connect all n components with exactly n-1 wires).
//   Component i is directly charged independently with probability q[i]/100;
//   wire e conducts independently with probability p[e]/100.  Component u is
//   charged iff some directly charged component reaches u through conducting
//   wires.  We need E[#charged] = sum_u P(u is charged).
//
// Two-pass tree DP on complement probabilities
//   down[u] = P(u is NOT charged by any source inside subtree(u))
//           = (1 - q[u]) * prod_{v child of u} (1 - p_uv * (1 - down[v])).
//   Why: child v's side fails to charge u iff wire (u,v) does not conduct OR
//   v itself is not charged from its own subtree; these events are
//   independent over children and over u's own source.
//
//   up[u] = P(u is NOT charged by any source outside subtree(u)).
//   Root: up[root] = 1 (no outside).  For a child v of u define
//       base = (1 - q[u]) * up[u],
//       e_w  = 1 - p_uw * (1 - down[w])   for every child w of u.
//   The probability that u escapes its own source, the part above u and the
//   other child subtrees is O_v = base * prod_{w != v} e_w; then v escapes
//   outside charging iff wire (u,v) blocks OR u is not charged by that part:
//       up[v] = 1 - p_uv * (1 - O_v).
//   O_v is obtained from prefix/suffix products over u's child list, so no
//   division by a possibly zero e_v is ever performed (nothing is clamped
//   either; all factors are probabilities in [0,1] by construction).
//
//   down[u] and up[u] depend on disjoint random variables, hence
//   P(u not charged at all) = down[u] * up[u], and the answer is
//   sum_u (1 - down[u] * up[u]), accumulated with Kahan summation so the
//   error of 5e5 additions stays far below 1e-7.
//
//   Edge cases: n = 1 -> answer q[1]/100.  p = 0 -> wire never conducts,
//   e = 1.  p = 100 -> e = down[v].  q = 0 / q = 100 are handled by the
//   formulas without branches.
//
// Complexity: O(n) time, O(n) memory; fully iterative, no recursion (n=5e5).
#include <cstdio>
#include <vector>
using namespace std;

static const int MAXN = 500005;
static int head[MAXN], eto[MAXN << 1], enxt[MAXN << 1], epc[MAXN << 1];
static int ecnt = 0;
static int qv[MAXN];
static double downp[MAXN], upp[MAXN];
static int par[MAXN], parp[MAXN], ordv[MAXN];
static int fchild[MAXN], nsib[MAXN];

static inline void addEdge(int u, int v, int p) {
    eto[ecnt] = v;
    epc[ecnt] = p;
    enxt[ecnt] = head[u];
    head[u] = ecnt++;
}

static char rbuf[1 << 20];
static int rlen = 0, rpos = 0;
static inline int gc(void) {
    if (rpos == rlen) {
        rlen = (int)fread(rbuf, 1, sizeof(rbuf), stdin);
        rpos = 0;
        if (rlen <= 0) return -1;
    }
    return (int)(unsigned char)rbuf[rpos++];
}
static inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') {
        sgn = -1;
        c = gc();
    }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    x = v * sgn;
    return true;
}

int main() {
    int n;
    if (!readInt(n)) return 0;
    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < n - 1; ++i) {
        int a, b, p;
        readInt(a);
        readInt(b);
        readInt(p);
        addEdge(a, b, p);
        addEdge(b, a, p);
    }
    for (int i = 1; i <= n; ++i) readInt(qv[i]);

    // BFS order from root 1; on a tree the parent test is enough.
    int qh = 0, qt = 0;
    ordv[qt++] = 1;
    par[1] = 0;
    parp[1] = 0;
    while (qh < qt) {
        int u = ordv[qh++];
        for (int e = head[u]; e != -1; e = enxt[e]) {
            int v = eto[e];
            if (v == par[u]) continue;
            par[v] = u;
            parp[v] = epc[e];
            ordv[qt++] = v;
        }
    }
    for (int i = 1; i <= n; ++i) fchild[i] = -1;
    for (int v = 2; v <= n; ++v) {
        nsib[v] = fchild[par[v]];
        fchild[par[v]] = v;
    }

    // Pass 1: bottom-up (reverse BFS order).
    for (int i = n - 1; i >= 0; --i) {
        int u = ordv[i];
        double val = 1.0 - qv[u] / 100.0;
        for (int v = fchild[u]; v != -1; v = nsib[v]) {
            double e = 1.0 - parp[v] / 100.0 * (1.0 - downp[v]);
            val *= e;
        }
        downp[u] = val;
    }

    // Pass 2: top-down, prefix/suffix products over each child list.
    upp[1] = 1.0;
    double ans = 0.0, comp = 0.0;  // Kahan accumulator
    vector<int> chv;
    vector<double> che;
    vector<double> suf;
    for (int i = 0; i < n; ++i) {
        int u = ordv[i];
        double notCharged = downp[u] * upp[u];
        double y = (1.0 - notCharged) - comp;
        double t = ans + y;
        comp = (t - ans) - y;
        ans = t;

        chv.clear();
        che.clear();
        for (int v = fchild[u]; v != -1; v = nsib[v]) {
            chv.push_back(v);
            che.push_back(1.0 - parp[v] / 100.0 * (1.0 - downp[v]));
        }
        int k = (int)chv.size();
        if (k == 0) continue;
        suf.assign(k + 1, 1.0);
        for (int j = k - 1; j >= 0; --j) suf[j] = suf[j + 1] * che[j];
        double base = (1.0 - qv[u] / 100.0) * upp[u];
        double pref = 1.0;
        for (int j = 0; j < k; ++j) {
            int v = chv[j];
            double others = base * pref * suf[j + 1];
            upp[v] = 1.0 - parp[v] / 100.0 * (1.0 - others);
            pref *= che[j];
        }
    }
    printf("%.6f\n", ans);
    return 0;
}
