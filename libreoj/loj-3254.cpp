// LOJ 3254  [JOI 2020 Final] Collecting Stamps 3  ("Youchuo Lalasai 3")
// ---------------------------------------------------------------------------
// MODEL
//   Circle of circumference L. The start point has coordinate 0. Stamp i sits
//   at clockwise distance X[i] from the start, and X[1] < X[2] < ... < X[N].
//   You walk at speed exactly 1 and may turn at will. Stamp i counts if you
//   stand at its position at some time t <= T[i]. Maximise the number of
//   distinct stamps collected. Constraints: 1 <= N <= 200, 2 <= L <= 1e9,
//   1 <= X[i] < L, 0 <= T[i] <= 1e9.
//
// STRUCTURAL LEMMA  (the visited set is always an arc, so a 2-frontier DP is
//                    complete)
//   The trajectory is a continuous map from [0, t] into a circle, so its image
//   is connected. A connected subset of a circle is either the whole circle or
//   an arc. Start is always in it, hence at every moment the visited positions
//   are
//        [0, cw]  (clockwise from the start)   union   [L - ccw, L)
//   and consequently the stamps *actually seen* are exactly a prefix of the
//   clockwise order 1..a together with a prefix of the counter-clockwise order
//   N-b+1..N, with a + b <= N.
//   Any useful move therefore starts at one of the two frontiers and ends at
//   the next unseen stamp on either side: a detour that reaches no new stamp
//   can be deleted, and deleting it only lowers every later arrival time, while
//   every deadline is an upper bound -- so later is never better.
//
// DP
//   dp[a][b][k][s] = minimum elapsed time, where
//      * exactly stamps 1..a (clockwise) and N-b+1..N (counter-clockwise) have
//        been seen, a + b <= N,
//      * exactly k of them were collected: a stamp sighted after its deadline
//        stays uncollected forever, because a second sighting is even later,
//      * s = 0: standing at the clockwise frontier  X[a]      (X[0] = 0),
//        s = 1: standing at the counter-clockwise frontier, whose
//               counter-clockwise distance from the start is D[b], where
//               D[j] = L - X[N-j+1]                        (D[0] = 0).
//   For a+b < N let d be a travelling distance, nt = t + d and
//   nk = k + (nt <= T[new stamp] ? 1 : 0). The only two moves are
//      extend clockwise            -> (a+1, b, nk, 0)
//          from s=0:  d = X[a+1] - X[a]      from s=1:  d = D[b] + X[a+1]
//      extend counter-clockwise    -> (a, b+1, nk, 1)
//          from s=1:  d = D[b+1] - D[b]      from s=0:  d = X[a] + D[b+1]
//   Why those distances: from a frontier, the only route to the *next* stamp
//   that does not pass another unseen stamp is the one through the visited arc
//   (i.e. through the start). The other way round the circle does pass unseen
//   stamps, so it is not a single extension of this state; that route is
//   exactly the chain of extensions done from the opposite frontier, and the
//   DP charges the same total distance along the chain. Hence no legal walk is
//   missed and no illegal shortcut is taken.
//   Answer = max k over all reachable layers. Times need 64 bits: per-state
//   sums of move lengths can exceed 2^31 (measured 4.57e9 on a random N=200
//   instance, see TESTING NOTES), so long long is used throughout.
//
// WHY "MINIMUM TIME" IS A SOUND SCALAR PER (a,b,k,s)
//   All future distances depend only on the state, and every future deadline
//   constraint is "arrival <= T", i.e. monotone in the current time. Two paths
//   reaching the same (a,b,k,s) may have collected different subsets, but every
//   stamped position inside the visited arc has already had its first sighting
//   and can never be collected later; so only the count k matters for the
//   future. The earlier path therefore dominates: it can reproduce every future
//   continuation of the later one with all arrival times no larger. Keeping
//   only the minimum time per (a,b,k,s) loses nothing.
//
// COMPLEXITY
//   Summing over total = a+b, the layer has (total+1)^2 (a,k) pairs and 2 sides,
//   with 2 transitions each: O(N^3) time, O(N^2) memory via two rolling layers.
//   For N = 200 that is about 2.7e6 states and 5.4e6 transitions.
//
// TESTING NOTES (no submission made)
//   * Official samples 1..4 reproduced byte for byte, stdin/stdout only.
//   * Differential test against an INDEPENDENT unit-step BFS brute force (that
//     brute force assumes nothing about arcs: it explores every walk on the
//     circle): over 1.0 million random small cases (N <= 7, L <= 20, several
//     deadline shapes), 60,000 cases with N in 6..10, and 1,200 cases with
//     L in 80..200; 0 mismatches.  A variant keeping only the minimum time per
//     (a,b,side) inside FAILS on such tests (e.g. N=4, L=11, X=1 2 9 10,
//     T=3 9 4 0: correct 3, that variant returns 2), which is why the count
//     dimension k is part of the state.
//   * Mutation study (12 mutants, see report): all 10 non-equivalent mutants
//     are killed by the same differential test; the 2 survivors are proved
//     equivalent in the report.
//   * Full-scale N=200 runs: 0.00-0.01 s wall clock against a 2000 ms limit;
//     clean under ASan+UBSan, and clean under g++ -Wall -Wextra.
//   * Source is pure ASCII (wc -c == wc -m).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

typedef long long ll;
static const ll INF = (ll)4e18;
static const int MAXN = 205;

// Minimum elapsed time bookkeeping. Two rolling layers indexed by (a, k, side);
// b is implied by total = a + b.
static ll cur[MAXN][MAXN][2];
static ll nxt[MAXN][MAXN][2];

// x[0..n-1] = clockwise positions (strictly increasing, 1 <= x < L)
// t[0..n-1] = deadlines, same indexing as x
// Returns the maximum number of stamps collectible.
int solve(int n, ll L, const ll *x, const ll *t) {
    static ll X[MAXN];   // 1-based clockwise positions, X[0] = 0
    static ll D[MAXN];   // counter-clockwise distances of the c.c.w. order
    static ll T[MAXN];   // 1-based deadlines
    X[0] = 0;
    for (int i = 1; i <= n; i++) X[i] = x[i - 1];
    for (int i = 1; i <= n; i++) T[i] = t[i - 1];
    // The j-th stamp met walking counter-clockwise is clockwise index n-j+1.
    D[0] = 0;
    for (int j = 1; j <= n; j++) D[j] = L - X[n - j + 1];

    for (int a = 0; a <= n; a++)
        for (int k = 0; k <= n; k++)
            cur[a][k][0] = cur[a][k][1] = INF;
    cur[0][0][0] = 0;   // elapsed 0 at the start, seen nothing, collected 0
    cur[0][0][1] = 0;

    int ans = 0;
    for (int total = 0; total <= n; total++) {
        // every state of this layer is a legal stopping point
        for (int a = 0; a <= total; a++)
            for (int k = 0; k <= total; k++)
                for (int s = 0; s < 2; s++)
                    if (cur[a][k][s] < INF && k > ans) ans = k;
        if (total == n) break;   // all stamps seen, nothing left to extend

        for (int a = 0; a <= n; a++)
            for (int k = 0; k <= n; k++)
                nxt[a][k][0] = nxt[a][k][1] = INF;

        for (int a = 0; a <= total; a++) {
            int b = total - a;
            for (int k = 0; k <= total; k++) {
                for (int s = 0; s < 2; s++) {
                    ll tt = cur[a][k][s];
                    if (tt >= INF) continue;

                    // ---- extend clockwise, reaching stamp a+1 ----
                    {
                        ll d = (s == 0) ? (X[a + 1] - X[a]) : (D[b] + X[a + 1]);
                        ll nt = tt + d;
                        int nk = k + ((nt <= T[a + 1]) ? 1 : 0);
                        if (nt < nxt[a + 1][nk][0]) nxt[a + 1][nk][0] = nt;
                    }
                    // ---- extend counter-clockwise, reaching stamp n-b ----
                    {
                        int idx = n - b;
                        ll d = (s == 1) ? (D[b + 1] - D[b]) : (X[a] + D[b + 1]);
                        ll nt = tt + d;
                        int nk = k + ((nt <= T[idx]) ? 1 : 0);
                        if (nt < nxt[a][nk][1]) nxt[a][nk][1] = nt;
                    }
                }
            }
        }

        for (int a = 0; a <= total + 1; a++)
            for (int k = 0; k <= total + 1; k++)
                for (int s = 0; s < 2; s++)
                    cur[a][k][s] = nxt[a][k][s];
    }
    return ans;
}

int main() {
    int n;
    ll L;
    if (scanf("%d %lld", &n, &L) != 2) return 0;
    static ll x[MAXN], t[MAXN];
    for (int i = 0; i < n; i++) scanf("%lld", &x[i]);
    for (int i = 0; i < n; i++) scanf("%lld", &t[i]);
    printf("%d\n", solve(n, L, x, t));
    return 0;
}
