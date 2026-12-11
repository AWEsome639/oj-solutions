// BZOJ P1444 [JSOI2009] "Interesting Game" (Hydro pid 994)
// n target strings of equal length l over the first m capital letters.
// A random string T is built by appending one letter per second, letter j with
// probability p[j]/q[j].  For every target string print the probability that it
// is the first one to appear as a substring of T, rounded to 2 decimals.
//
// Model: build the Aho-Corasick automaton of the n strings.  Walking the text
// means walking this automaton.  A node is "terminal" when it carries an
// output (its own end or one inherited along a suffix link).  The walk stops as
// soon as a terminal node is reached; which pattern that node carries decides
// the winner.
//
// Let P[v] be the probability that the walk ever visits the non-terminal node
// v.  For the root P[root] = 1 + (flow coming back), for every other node
// P[v] = (flow coming in).  That is a linear system
//        P[v] - sum_u A[v][u] P[u] = [v == root]
// with A[v][u] = sum of letter probabilities taking u to v.  It is solved by
// Gauss elimination with partial pivoting (at most n*l+1 <= 101 unknowns).
// The answer of pattern i is sum over u,letter of P[u]*w when u --letter-->
// a terminal node carrying i.

#include <cstdio>
#include <cstring>
#include <cmath>

static const int MAXNODE = 105;
static const int MAXP = 12;

int n, l, m;
double w[26];
char pat[MAXP][MAXP];

int nxt[MAXNODE][26];
int failArr[MAXNODE];
int outOf[MAXNODE];       /* pattern index carried by the node, -1 if none */
int goTo[MAXNODE][26];
int nodeCnt;

static int idxOf[MAXNODE];
static double mat[MAXNODE][MAXNODE + 1];
static double P[MAXNODE];
static double ans[MAXP];

int main() {
    if (scanf("%d %d %d", &n, &l, &m) != 3) return 0;
    for (int i = 0; i < m; ++i) {
        int p, q;
        scanf("%d %d", &p, &q);
        w[i] = (q == 0) ? 0.0 : (double)p / (double)q;
    }
    for (int i = 0; i < n; ++i) scanf("%s", pat[i]);

    /* ---- build the trie ---- */
    nodeCnt = 1;
    memset(nxt, 0, sizeof(nxt));
    for (int i = 0; i < MAXNODE; ++i) outOf[i] = -1;
    for (int i = 0; i < n; ++i) {
        int cur = 0;
        for (int k = 0; k < l; ++k) {
            int c = pat[i][k] - 'A';
            if (nxt[cur][c] == 0) {
                nxt[cur][c] = nodeCnt;
                ++nodeCnt;
            }
            cur = nxt[cur][c];
        }
        if (outOf[cur] < 0) outOf[cur] = i;   /* duplicated strings: first wins */
    }

    /* ---- BFS: fail links, inherited outputs, full transition table ---- */
    int queue_[MAXNODE], qh = 0, qt = 0;
    failArr[0] = 0;
    for (int c = 0; c < 26; ++c) {
        if (nxt[0][c]) {
            int v = nxt[0][c];
            failArr[v] = 0;
            goTo[0][c] = v;
            queue_[qt++] = v;
        } else {
            goTo[0][c] = 0;
        }
    }
    while (qh < qt) {
        int u = queue_[qh++];
        if (outOf[u] < 0 && outOf[failArr[u]] >= 0) outOf[u] = outOf[failArr[u]];
        for (int c = 0; c < 26; ++c) {
            int v = nxt[u][c];
            if (v) {
                failArr[v] = goTo[failArr[u]][c];
                goTo[u][c] = v;
                queue_[qt++] = v;
            } else {
                goTo[u][c] = goTo[failArr[u]][c];
            }
        }
    }

    /* ---- collect non-terminal nodes ---- */
    int N = 0;
    for (int v = 0; v < nodeCnt; ++v) {
        if (outOf[v] >= 0) {
            idxOf[v] = -1;
        } else {
            idxOf[v] = N++;
        }
    }
    if (N == 0) {                      /* impossible: root is never terminal */
        for (int i = 0; i < n; ++i) printf("0.00\n");
        return 0;
    }

    /* ---- build the linear system ---- */
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= N; ++j) mat[i][j] = 0.0;
    }
    for (int v = 0; v < nodeCnt; ++v) {
        if (idxOf[v] < 0) continue;
        int row = idxOf[v];
        mat[row][row] += 1.0;
        if (v == 0) mat[row][N] = 1.0;
        for (int c = 0; c < 26; ++c) {
            if (w[c] <= 0.0) continue;
            int u = goTo[v][c];
            if (outOf[u] >= 0) continue;          /* absorbed, no state flow */
            mat[idxOf[u]][row] -= w[c];
        }
    }

    /* ---- Gauss elimination with partial pivoting ---- */
    for (int col = 0; col < N; ++col) {
        int piv = col;
        double best = fabs(mat[col][col]);
        for (int r = col + 1; r < N; ++r) {
            double val = fabs(mat[r][col]);
            if (val > best) { best = val; piv = r; }
        }
        if (best < 1e-15) continue;               /* singular row: leave as is */
        if (piv != col) {
            for (int k = col; k <= N; ++k) {
                double tmp = mat[col][k]; mat[col][k] = mat[piv][k]; mat[piv][k] = tmp;
            }
        }
        double d = mat[col][col];
        for (int r = 0; r < N; ++r) {
            if (r == col) continue;
            double fct = mat[r][col] / d;
            if (fct == 0.0) continue;
            for (int k = col; k <= N; ++k) mat[r][k] -= fct * mat[col][k];
        }
    }
    for (int i = 0; i < N; ++i) {
        P[i] = (fabs(mat[i][i]) < 1e-15) ? 0.0 : mat[i][N] / mat[i][i];
    }

    /* ---- distribute absorbed flow to the winning patterns ---- */
    for (int i = 0; i < n; ++i) ans[i] = 0.0;
    for (int v = 0; v < nodeCnt; ++v) {
        if (idxOf[v] < 0) continue;
        double pv = P[idxOf[v]];
        if (pv <= 0.0) continue;
        for (int c = 0; c < 26; ++c) {
            if (w[c] <= 0.0) continue;
            int u = goTo[v][c];
            if (outOf[u] >= 0) ans[outOf[u]] += pv * w[c];
        }
    }

    for (int i = 0; i < n; ++i) {
        double a = ans[i];
        if (a < 0.0 && a > -1e-12) a = 0.0;
        printf("%.2f\n", a);
    }
    return 0;
}
