// Hydro problem loj-P2007 -- "SCOI2015 Flag Plan" (LibreOJ #2007)
//
// Statement (recovered from a mirror, the judge page itself is behind Cerberus):
//   N soldiers, M posts numbered 1..M clockwise on a circular border of length M.
//   Soldier i patrols the clockwise arc from C_i to D_i (if D_i < C_i the arc
//   crosses post M). No soldier's arc is contained in another soldier's arc.
//   For every soldier i output the minimum number of soldiers that, including
//   i, cover the whole border. Output: n integers on ONE line.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Step 1 -- cut the circle.  Turn arc (C,D) into the ordinary interval [l,r]:
//     l = C, r = D, and if r <= l then r += M.
//   Now 0 < r - l <= M and an arc crossing post M simply has r > M.  Sort the
//   n intervals by l and append a shifted copy (l+M, r+M) of each one.  On the
//   circle "cover everything" is the same as: for the interval of soldier i,
//   cover the whole segment [l_i, l_i + M].  The shifted copies represent the
//   same arcs seen after one full turn, so a chain of intervals that reaches
//   r >= l_i + M covers the circle (Step 2 explains why no soldier is reused).
//
// Step 2 -- greedy.  Suppose the current chain already covers up to R.  Any
//   continuation must use an interval with l <= R; among those, taking the one
//   with the largest r is never worse (exchange argument: replace the interval
//   the optimum uses next by the max-r one, the covered prefix only grows).
//   So define
//        nxt[x] = argmax r over { y : l_y <= r_x },
//   and set nxt[x] = x when no interval extends r_x (dead end).
//   Implementation: sort by l, take p = last index with l <= r_x via binary
//   search, and use a prefix maximum of r on [0..p].  A plain "last index with
//   l <= r_x" is NOT correct (that interval may have a small r); the prefix
//   maximum is.
//   Because nxt[x] is only accepted when r_{nxt[x]} > r_x, the right endpoint
//   strictly increases along nxt, so nxt is a forest of simple chains: no
//   cycles.  The statement also guarantees that no arc contains another one,
//   hence after sorting by l the r values increase as well; a successor with
//   larger r therefore has a strictly larger index, the chain never walks back
//   and never uses the same soldier (or a copy of him) twice.
//
// Step 3 -- binary lifting.  nxt is a memoryless function: after k jumps the
//   state depends only on the current interval.  Hence powers compose,
//        up[0][x] = nxt[x],   up[k][x] = up[k-1][ up[k-1][x] ],
//   and up[k][x] is exactly the interval reached after 2^k greedy jumps.
//   For a query starting at s = position of soldier i:
//        used = 1 (soldier i itself), cur = s, target = l_s + M.
//        for k = LOG-1 .. 0:
//            j = up[k][cur];
//            if r_j < target:  cur = j; used += 2^k;      // 2^k more soldiers
//        answer = used + 1;                                // last soldier
//   The descending powers build the largest number of jumps that still stays
//   strictly before target, which is precisely the greedy count minus one; the
//   last jump lands on the first interval reaching target.  O(log n) per query.
//
// Step 4 -- edge cases.  If r_s >= target already (a single full lap, only
//   possible for a degenerate input) the answer is 1.  If the chain gets stuck
//   before target the instance is not coverable; the statement guarantees it is,
//   and we still print -1 instead of looping forever.
//
// Complexity: O(n log n) time, O(n log n) memory (49.4 MB measured at n = 2e5).
// ---------------------------------------------------------------------------

#include <cstdio>
#include <algorithm>

using namespace std;

enum { MAXN = 200005, LOG = 19 };   // 2^18 > 2e5 jumps, so 19 levels suffice

struct Seg {
    long long l, r;                 // endpoints of the arc, r may exceed M
    int id;                         // original soldier id, -1 for a shifted copy
};

static Seg seg[2 * MAXN];
static long long leftEnd[2 * MAXN];  // seg[i].l, for binary search
static int prefBest[2 * MAXN];       // index of maximum r on prefix [0..i]
static int pos0[MAXN];               // sorted position of soldier i's own arc
static int nxt[2 * MAXN];            // greedy successor
static int up[LOG][2 * MAXN];        // binary lifting table
static int ans[MAXN];

int main() {
    int n;
    long long m;
    if (scanf("%d %lld", &n, &m) != 2) return 0;

    int tot = 0;
    for (int i = 0; i < n; ++i) {
        long long c, d;
        if (scanf("%lld %lld", &c, &d) != 2) return 0;
        if (d <= c) d += m;          // arc crosses post M (d == c: full lap)
        seg[tot].l = c;         seg[tot].r = d;         seg[tot].id = i;   ++tot;
        seg[tot].l = c + m;     seg[tot].r = d + m;     seg[tot].id = -1;  ++tot;
    }

    sort(seg, seg + tot, [](const Seg &a, const Seg &b) {
        if (a.l != b.l) return a.l < b.l;
        return a.r < b.r;
    });

    for (int i = 0; i < tot; ++i) {
        leftEnd[i] = seg[i].l;
        if (seg[i].id >= 0) pos0[seg[i].id] = i;
    }

    // prefBest[i] = index of the interval with the largest r among seg[0..i]
    prefBest[0] = 0;
    for (int i = 1; i < tot; ++i) {
        int p = prefBest[i - 1];
        prefBest[i] = (seg[i].r > seg[p].r) ? i : p;
    }

    // nxt[x]: best interval whose left end is reachable from seg[x].r
    for (int i = 0; i < tot; ++i) {
        int p = int(upper_bound(leftEnd, leftEnd + tot, seg[i].r) - leftEnd) - 1;
        int cand = (p < 0) ? i : prefBest[p];
        nxt[i] = (seg[cand].r > seg[i].r) ? cand : i;   // strict progress or stop
    }

    for (int i = 0; i < tot; ++i) up[0][i] = nxt[i];
    for (int k = 1; k < LOG; ++k)
        for (int i = 0; i < tot; ++i)
            up[k][i] = up[k - 1][up[k - 1][i]];

    for (int i = 0; i < n; ++i) {
        int s = pos0[i];
        long long target = seg[s].l + m;   // cover [l_s, l_s + m]
        if (seg[s].r >= target) {          // degenerate full lap
            ans[i] = 1;
            continue;
        }
        int cur = s, used = 1;             // soldier s is mandatory
        for (int k = LOG - 1; k >= 0; --k) {
            int j = up[k][cur];
            if (seg[j].r < target) {       // this 2^k jump is still safe
                cur = j;
                used += (1 << k);
            }
        }
        if (seg[cur].r < target && nxt[cur] == cur) {
            ans[i] = -1;                   // not coverable (excluded by constraints)
        } else {
            ans[i] = used + 1;             // one more soldier reaches the target
        }
    }

    for (int i = 0; i < n; ++i) printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
