// Hydro luogu-P7167  [eJOI 2020] Fountain (Day1)
// Pure ASCII, C++14, scanf based, no fread, no recursion.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Discs 1..N top -> bottom; disc i has diameter D[i] and capacity C[i].
// Pour V into disc R.  The disc keeps min(V, C) and the excess overflows to
// the first disc strictly below with larger diameter; repeat.  If no such
// disc exists the remaining water falls into the pool (answer 0).
//
// Observation 1 (fixed successor).  The disc that disc i overflows into does
// not depend on how much water arrives:
//     nxt[i] = min{ j > i : D[j] > D[i] },   0 if no such j.
// So every query walks the fixed chain
//     R -> nxt[R] -> nxt[nxt[R]] -> ... -> 0
// and stops at the first chain node x whose capacity is at least the water
// still flowing when it arrives at x.  Since C[i] >= 1, that is exactly the
// first chain node x with  sum_{y in chain R..x} C[y] >= V.
//
// Observation 2 (nxt by monotone stack).  Scan i = N..1 keeping a stack of
// indices whose D is strictly decreasing from bottom to top.  Before pushing
// i, pop every top with D[top] <= D[i].  Such a disc is dominated by i:
// i is closer to every earlier position and at least as tall, so it can
// never be the first strictly-taller disc for any j < i.  The remaining top
// is then the nearest index > i with D > D[i].               O(N)
//
// Observation 3 (binary lifting over the chain).
//     up[k][i]  = node reached after 2^k successor jumps from i
//     cap[k][i] = total capacity of the 2^k nodes
//                 i, nxt[i], ..., up[k][i] - exclusive  (2^k nodes)
// with the sentinel 0: up[0][0] = 0, cap[0][0] = 0.  Hence
//     up[k+1][i]  = up[k][ up[k][i] ]
//     cap[k+1][i] = cap[k][i] + cap[k][ up[k][i] ]
// For a query (R,V): pos = R, rem = V.  For k = LOG-1..0, if the whole
// 2^k-node block still holds less than rem (cap[k][pos] < rem) then skip it:
// rem -= cap[k][pos], pos = up[k][pos].  When no block can be skipped, pos is
// the first chain node whose cumulative capacity reaches V, i.e. the answer.
// pos == 0 means the chain was exhausted and the water reaches the pool.
//
// Note on equal diameters: water stops only on a STRICTLY larger disc, so the
// stack pops D[top] <= D[i] (equal diameters are transparent).  Using < there
// is the classic wrong answer; see the stress-test negative control.
//
// Complexity: O((N + Q) log N) time, O(N log N) memory.  Everything is
// iterative, so a chain of length N cannot overflow the call stack.
// ---------------------------------------------------------------------------

#include <cstdio>

static const int MAXN = 100000;
static const int LOG = 18;  // 2^17 = 131072 > MAXN, so 18 levels suffice

static int D[MAXN + 1];
static int C[MAXN + 1];
static int stk[MAXN + 1];

static int up[LOG][MAXN + 1];
static long long cap[LOG][MAXN + 1];

// Nearest strictly taller disc below each disc + doubling tables.
static void build(int n) {
    int top = 0;
    for (int i = n; i >= 1; --i) {
        while (top > 0 && D[stk[top]] <= D[i]) --top;
        up[0][i] = (top > 0) ? stk[top] : 0;
        cap[0][i] = C[i];
        stk[++top] = i;
    }
    up[0][0] = 0;
    cap[0][0] = 0;
    for (int k = 1; k < LOG; ++k) {
        for (int i = 0; i <= n; ++i) {
            int mid = up[k - 1][i];
            up[k][i] = up[k - 1][mid];
            cap[k][i] = cap[k - 1][i] + cap[k - 1][mid];
        }
    }
}

// Where the water poured into disc r with volume v finally stops.
static int answer(int r, long long v) {
    int pos = r;
    long long rem = v;
    for (int k = LOG - 1; k >= 0; --k) {
        if (pos == 0) break;
        if (cap[k][pos] < rem) {  // 2^k whole discs still cannot hold it
            rem -= cap[k][pos];
            pos = up[k][pos];
        }
    }
    return pos;
}

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d %d", &D[i], &C[i]);
    build(n);
    for (int t = 0; t < q; ++t) {
        int r;
        long long v;
        scanf("%d %lld", &r, &v);
        printf("%d\n", answer(r, v));
    }
    return 0;
}
