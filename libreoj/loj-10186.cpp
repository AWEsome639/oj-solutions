// LOJ 10186 "Task Scheduling 3" (YBT 5.6 example 3; original: SDOI 2012)
// ---------------------------------------------------------------------------
// Problem restated
//   n tasks must be processed in the given order. The machine splits them into
//   consecutive non-empty batches. Before every batch the machine needs S time
//   units of setup; a batch finishes after setup + the sum of T of its tasks.
//   All tasks of one batch finish at the same moment. Task i costs
//   (its finish time) * C_i. Minimize the total cost.
//   n <= 3e5, 1 <= S <= 256, |T_i| <= 256, 0 <= C_i <= 256, T_i may be < 0.
//
// Derivation (proof)
//   Let ST[i] = sum_{k<=i} T_k, SC[i] = sum_{k<=i} C_k, A = SC[n].
//   For a fixed partition, task k finishes at the sum of durations of all
//   batches that start at or before k. Therefore
//       total = sum_k C_k * sum_{batch b, start(b)<=k} dur(b)
//             = sum_b dur(b) * sum_{k>=start(b)} C_k
//             = sum_b (S + ST[end(b)] - ST[start(b)-1]) * (A - SC[start(b)-1]).
//   Let f[i] be the minimum of that accumulated sum over partitions of the
//   prefix 1..i, where each batch is already charged with the suffix of C from
//   its start to n (including tasks after i on purpose: those batches delay
//   them as well). Then f[0] = 0 and for the last batch (j+1..i):
//       f[i] = min_{0<=j<i} { f[j] + (S + ST[i] - ST[j]) * (A - SC[j]) }.
//   The answer is f[n]. This identity is exact because every batch is counted
//   once, and the sum over batches equals the sum over tasks of finish*C.
//
// Slope optimization
//   Put q = S + ST[i]. The expression above is
//       f[j] + (q - ST[j]) * (A - SC[j])
//     = (A - SC[j]) * q + ( f[j] - ST[j] * (A - SC[j]) ).
//   So each j is a line y = m_j*q + b_j with m_j = A - SC[j],
//   b_j = f[j] - ST[j]*(A - SC[j]); f[i] is the minimum at q = S + ST[i].
//   C_i >= 0 makes the slopes non-increasing, but T_i can be negative, hence
//   the query points q_i = S + ST[i] are NOT monotone. A monotone pointer on
//   the hull would be wrong. We store the lines in a Li Chao tree over the
//   compressed set of the actual query points (negative values included), so
//   every insertion/query is O(log n) and order does not matter.
//
// Bounds / overflow
//   |ST|, SC, A <= 3e5*256 = 7.68e7; |f| <= 1.2e16; every line value is
//   within +-2.4e16, so signed 64-bit (9.22e18) is enough. No modulo, no
//   division, so modular inverse is not applicable.
//   Memory: 4*(number of distinct q values) lines, at most 1.2e6 lines
//   (19.2 MB) < 512 MiB.
//
// Complexity: O(n log n) time, O(n) memory.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

static const ll INF = 4000000000000000000LL;   /* 4e18, safely inside ll */

struct Line {
    ll m;
    ll b;
    ll eval(ll x) const { return m * x + b; }
};

static vector<ll> xs;          /* sorted distinct query points */
static vector<Line> seg;       /* Li Chao tree nodes */
static vector<unsigned char> used;

/* Insert line nw on the discrete domain xs[l..r]. */
static void add_line(Line nw, int p, int l, int r) {
    if (!used[p]) {
        seg[p] = nw;
        used[p] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    bool lef = nw.eval(xs[l]) < seg[p].eval(xs[l]);
    bool midb = nw.eval(xs[mid]) < seg[p].eval(xs[mid]);
    if (midb) swap(seg[p], nw);
    if (l == r) return;
    if (lef != midb) add_line(nw, p << 1, l, mid);
    else add_line(nw, (p << 1) | 1, mid + 1, r);
}

/* Minimum value at xs[idx] among all inserted lines. */
static ll query(int idx, int p, int l, int r) {
    ll res = used[p] ? seg[p].eval(xs[idx]) : INF;
    if (l == r) return res;
    int mid = (l + r) >> 1;
    ll other;
    if (idx <= mid) other = query(idx, p << 1, l, mid);
    else other = query(idx, (p << 1) | 1, mid + 1, r);
    return other < res ? other : res;
}

int main() {
    int n;
    ll S;
    if (scanf("%d %lld", &n, &S) != 2) return 0;

    vector<ll> T(n + 1), C(n + 1), ST(n + 1), SC(n + 1);
    for (int i = 1; i <= n; ++i) {
        if (scanf("%lld %lld", &T[i], &C[i]) != 2) return 0;
        ST[i] = ST[i - 1] + T[i];
        SC[i] = SC[i - 1] + C[i];
    }
    const ll A = SC[n];

    xs.reserve(n);
    for (int i = 1; i <= n; ++i) xs.push_back(S + ST[i]);
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = (int)xs.size();
    if (m == 0) {                 /* n = 0 is outside the constraints */
        printf("0\n");
        return 0;
    }
    seg.assign((size_t)4 * m, Line());
    used.assign((size_t)4 * m, 0);

    /* j = 0: line (A, 0); f[0] = 0, ST[0] = SC[0] = 0. */
    Line first;
    first.m = A;
    first.b = 0;
    add_line(first, 1, 0, m - 1);

    ll answer = 0;
    for (int i = 1; i <= n; ++i) {
        ll q = S + ST[i];
        int idx = (int)(lower_bound(xs.begin(), xs.end(), q) - xs.begin());
        ll fi = query(idx, 1, 0, m - 1);
        if (i == n) {
            answer = fi;
            break;
        }
        Line ln;
        ln.m = A - SC[i];
        ln.b = fi - ST[i] * ln.m;
        add_line(ln, 1, 0, m - 1);
    }
    printf("%lld\n", answer);
    return 0;
}
