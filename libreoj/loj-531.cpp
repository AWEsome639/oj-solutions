// LOJ 531 "LibreOJ beta Round #5" Game
// ---------------------------------------------------------------
// Model
//   Move: variable a -> any i with f[i] = a, i.e. walk on the reverse
//   graph of f. Start at 1. Player unable to move loses; infinite play
//   (2n moves) is a draw. Guarantee of the statement means the template
//   is one directed cycle with in-trees rooted on it.
//
// Tree nodes (never on the cycle)
//   Their reverse children are tree nodes only, game is a finite DAG:
//   value(x) = W iff some child has value L, else L.  Computed once by
//   peeling leaves upwards (Kahn on in-degree), O(n).
//
// Cycle nodes
//   For a cycle node m let flag L[m] = 1 iff it owns a tree child whose
//   value is L.  Then "the player to move here can win at once" is L[m].
//   If no cycle node has L[m] = 1, both players can always walk around
//   the cycle, so the answer is a draw (2).  Otherwise let d(x) be the
//   distance from x to the nearest node with L = 1 walking BACKWARDS
//   along the cycle; value(x) = W iff d(x) is even (parity of a single
//   forced alternation chain, the nearest W node breaks the ring).
//
// One query (u = c[i], v = c[j] on the cycle, c[0] = node 1)
//   - new cycle is c[j], c[j+1], ..., c[i] (cyclic, size s);
//   - the nodes c[i+1], ..., c[j-1] leave the cycle and become a chain
//     hanging under c[j] (c[j-1] already points to c[j]);
//   - chain values alternate: node has W if its own L flag is 1,
//     otherwise it is the negation of the previous chain node;
//   - so W'[j] = L[j] OR (value of the chain's last node is L);
//   - if node 1 lies on the new cycle: scan backwards for the nearest
//     W' node, answer = parity of the distance;
//     if node 1 lies on the chain: its value comes from the chain rule.
//   Every step is a couple of lookups in precomputed "previous L" arrays
//   over the doubled cycle, therefore O(1) per query, O(n + q) total.
// ---------------------------------------------------------------
// Pure ASCII on purpose (byte discipline of this task).
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int MAXN = 1000005;

static int f[MAXN];
static int indeg[MAXN];
static int que[MAXN];        // Kahn queue / pop order
static int popd[MAXN];       // nodes in peeling order (leaves first)
static int cntL[MAXN];       // number of L children already finalized
static unsigned char onc[MAXN];   // 1 = on the cycle
static unsigned char valArr[MAXN]; // 0 = L, 1 = W (tree nodes only)
static unsigned char LfNode[MAXN];
static int cyc[MAXN], idxOf[MAXN], Lf[MAXN];
static int pl[2 * MAXN];     // pl[x] = last y <= x with Lf[y % k] == 1

static char IB[1 << 20];
static size_t ip = 0, il = 0;

static inline int gc() {
    if (ip == il) {
        il = fread(IB, 1, sizeof(IB), stdin);
        ip = 0;
        if (il == 0) return -1;
    }
    return (unsigned char)IB[ip++];
}
static inline int rdInt() {
    int c = gc();
    while (c >= 0 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = rdInt(), q = rdInt();
    for (int i = 1; i <= n; i++) f[i] = rdInt();

    // ---- pass 1: peel trees to identify the unique cycle -----------------
    for (int i = 1; i <= n; i++) indeg[f[i]]++;
    int head = 0, tail = 0;
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) que[tail++] = i;
    int np = 0;
    for (int i = 1; i <= n; i++) onc[i] = 1;
    while (head < tail) {
        int x = que[head++];
        onc[x] = 0;
        popd[np++] = x;
        int p = f[x];
        if (--indeg[p] == 0) que[tail++] = p;
    }

    // ---- pass 2: tree game values, children before parents --------------
    for (int t = 0; t < np; t++) {
        int x = popd[t];
        valArr[x] = (cntL[x] > 0) ? 1 : 0;
        int p = f[x];
        if (onc[p]) {
            if (valArr[x] == 0) LfNode[p] = 1;
        } else if (valArr[x] == 0) {
            cntL[p]++;
        }
    }

    // ---- cycle order, c[0] = node 1 when 1 is on the cycle --------------
    int k = 0, st = 0;
    for (int i = 1; i <= n; i++) if (onc[i]) { st = i; break; }
    if (st) {
        if (onc[1]) st = 1;
        int cur = st;
        do { cyc[k++] = cur; cur = f[cur]; } while (cur != st);
        for (int m = 0; m < k; m++) { idxOf[cyc[m]] = m; Lf[m] = LfNode[cyc[m]]; }
    }

    int constAnswer = -1, templateAns = -1;
    if (!onc[1]) {
        constAnswer = (valArr[1] == 1) ? 1 : 0;   // node 1 is inside a tree
    } else {
        // literal "previous L" table on the doubled cycle
        int last = -1;
        for (int x = 0; x < 2 * k; x++) {
            if (Lf[x % k]) last = x;
            pl[x] = last;
        }
        int d = -1;
        for (int m = 0; m < k; m++) {
            if (Lf[(0 - m + k) % k]) { d = m; break; }
        }
        templateAns = (d < 0) ? 2 : ((d % 2 == 0) ? 1 : 0);
    }

    char *out = (char *)malloc((size_t)q * 2 + 16);
    size_t on = 0;
    for (int qi = 0; qi < q; qi++) {
        int u = rdInt(), v = rdInt();
        int r;
        if (constAnswer >= 0) {
            r = constAnswer;
        } else {
            int i = idxOf[u], j = idxOf[v];
            int s = (i - j + k) % k + 1;      // size of the new cycle
            if (s == k) {
                r = templateAns;              // v == f[u], nothing changes
            } else {
                int b = (i + 1) % k;          // first node of the chain
                int ln = k - s;               // chain length, >= 1
                int e = b + ln - 1;           // last chain node (doubled id)
                int qq = pl[e];
                int endW = (qq >= b) ? (((e - qq) % 2 == 0) ? 1 : 0)
                                     : (((e - b) % 2 == 1) ? 1 : 0);
                int Wj = (Lf[j] || !endW) ? 1 : 0;
                int z = (0 - j + k) % k;      // position of node 1 in the list
                if (z < s) {
                    // node 1 is on the new cycle: nearest W walking backwards
                    int jj = j + z;
                    int d = -1;
                    int y = pl[jj];
                    if (y >= j + 1) {
                        d = jj - y;
                    } else if (Wj) {
                        d = jj - j;
                    } else {
                        int y2 = pl[j + s - 1];
                        if (y2 >= jj + 1) d = z + s - (y2 - j);
                    }
                    r = (d < 0) ? 2 : ((d % 2 == 0) ? 1 : 0);
                } else {
                    // node 1 fell into the chain
                    int x = (b == 0) ? 0 : k;
                    int p = pl[x];
                    int w1 = (p >= b) ? (((x - p) % 2 == 0) ? 1 : 0)
                                      : (((x - b) % 2 == 1) ? 1 : 0);
                    r = w1 ? 1 : 0;
                }
            }
        }
        out[on++] = (char)('0' + r);
        out[on++] = '\n';
    }
    fwrite(out, 1, on, stdout);
    return 0;
}
