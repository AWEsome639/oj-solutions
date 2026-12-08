// LOJ 2031 [SDOI2016] number pairing   (LibreOJ, Traditional, checker = lines)
// ---------------------------------------------------------------------------
// TASK
//   n types of numbers: type i has value a_i, b_i copies, weight c_i.
//   Types i,j may be paired iff a_i is a multiple of a_j (or vice versa) and the
//   quotient is a prime.  Pairing one copy of i with one copy of j consumes one
//   copy of each and earns c_i*c_j.  Every copy is used at most once.  Maximise
//   the NUMBER of pairs subject to "total earned value >= 0".
//
// MODEL (bipartite b-matching)
//   Let Om(x) = number of prime factors of x counted with multiplicity.
//   If y = x*prime then Om(y) = Om(x)+1, so a legal pair always joins an
//   even-Om type with an odd-Om type.  Hence the pairs form a bipartite graph:
//   left = {i : Om(a_i) even}, right = {i : Om(a_i) odd}, edge i->j whenever
//   min|max and Om(max)-Om(min) == 1 and max % min == 0.
//   (Om(max)-Om(min) == 1 with min|max  <=>  max/min is prime: Om(m)==1 <=> m
//   prime, and Om is additive on min|max.  This avoids any per-pair primality
//   test.)
//   Build the flow network  S -> left (cap b_i, cost 0),
//   left -> right (cap +inf, cost c_i*c_j), right -> T (cap b_j, cost 0).
//   An integral flow of value f is exactly a choice of f pairs, and its cost is
//   the total value.  So we need the largest f for which the MAXIMUM cost of a
//   flow of value f is >= 0.
//
// WHY SUCCESSIVE LONGEST PATHS ANSWERS THAT
//   Start from the empty flow (the only flow of value 0, and it is optimal).
//   Augmenting along a maximum-cost augmenting path every time yields, for every
//   value f, a flow of value f of maximum cost (standard min-cost-flow theory:
//   path costs are non-increasing, no positive cycle ever appears in the
//   residual graph).  Let p_1 >= p_2 >= ... be those path costs with bottleneck
//   sizes f_1, f_2, ... .  The optimum value for f pairs is the sum of the f
//   largest marginal costs, i.e. a prefix of this sequence.  Therefore the
//   largest feasible f is found by walking the sequence and taking a unit
//   whenever the running value stays >= 0:
//     * p >= 0 : take the whole bottleneck (never hurts), value grows.
//     * p <  0 : take k = min(bottleneck, floor(value/|p|)) units.
//                If k == bottleneck the path is used up, keep going.
//                If k <  bottleneck the budget is gone, and every later path has
//                cost <= p, i.e. |cost| >= |p| > remaining value, so no later
//                unit is affordable -> stop.  This is also correct because
//                value stays >= 0: value - k*|p| = value mod |p|.
//
// BUG HISTORY (submission 2643074, WA 50/100, 2026-12-04, 20 ms / 536 KB)
//   The old version did the p < 0 step with "take min(bottleneck, budget) units
//   and break UNCONDITIONALLY".  Breaking after the *bottleneck* was used up is
//   wrong: the budget is not exhausted, and a later (slightly worse, still
//   affordable) path may still exist.  Minimal counterexample (kept in the
//   tests, answer 5, old program printed 3):
//     5 / 16 72 15 48 24 / 2 2 2 6 3 / 4 5 5 -2 2
//   legal pairs: (16,48) val -8 cap 2, (72,24) val +10 cap 2, (48,24) val -4
//   cap 3.  Old run: +10 x2 (value 20, 2 pairs), then the -4 path whose
//   bottleneck is 1 (b_24 < capacity): it took that single unit, value 16,
//   3 pairs, and stopped.  But the -8 path (16,48) was still affordable
//   (value 20 -> take 2 units costs 16, leaves 4 >= 0): 2+2+1 = 5 pairs with
//   value 4-4+... = 0.  Correct handling: 20/4 = 5 >= bottleneck 1, so the
//   path is merely used up -> continue.
//
// COMPLEXITY
//   Om by trial division: O(n*sqrt(max a)) = trivial for n <= 200.
//   Network: <= 202 nodes, <= 2*(100*100 + 200) arcs.  Each augmentation pushes
//   a whole bottleneck (or breaks), so <= number of arcs augmentations, each one
//   an SPFA longest path on a tiny graph.  Well under the 1000 ms limit; the
//   measured worst case is a few tens of milliseconds.
//   Cost/answer arithmetic needs 64 bits: c_i*c_j <= 1e10, pairs <= 1e7,
//   total value <= 1e17 < 2^63; the ans (pairs) <= 1e7.
#include <cstdio>
#include <cstring>
#include <deque>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 205;
static const int MAXE = 2 * (100 * 100 + 2 * 205) + 10;
static const int BIGCAP = 1000000000;
static const ll NEG = -((ll)1 << 62);

static int n;
static ll a[MAXN], c[MAXN];
static int b[MAXN], om[MAXN], side[MAXN];

static int head[MAXN], nxt[MAXE], to[MAXE], cap[MAXE];
static ll cst[MAXE];
static int nE;

static ll dist_[MAXN];
static int preNode[MAXN], preEdge[MAXN];
static bool inq[MAXN];

static void addEdge(int u, int v, int cp, ll cs) {
    to[nE] = v; cap[nE] = cp; cst[nE] = cs; nxt[nE] = head[u]; head[u] = nE++;
    to[nE] = u; cap[nE] = 0; cst[nE] = -cs; nxt[nE] = head[v]; head[v] = nE++;
}

static int omegaOf(ll x) {
    int cnt = 0;
    for (ll d = 2; d * d <= x; d++)
        while (x % d == 0) { x /= d; cnt++; }
    if (x > 1) cnt++;
    return cnt;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    for (int i = 0; i < n; i++) scanf("%d", &b[i]);
    for (int i = 0; i < n; i++) scanf("%lld", &c[i]);

    for (int i = 0; i < n; i++) {
        om[i] = omegaOf(a[i]);
        side[i] = om[i] & 1;             // 0 = left (even), 1 = right (odd)
    }

    int S = n, T = n + 1;
    memset(head, -1, sizeof(head));
    nE = 0;
    for (int i = 0; i < n; i++) {
        if (side[i] == 0) addEdge(S, i, b[i], 0);
        else              addEdge(i, T, b[i], 0);
    }
    // i is on the left (Om even), j on the right (Om odd).  A legal pair needs
    // one value to divide the other with quotient prime, i.e. Om differs by 1.
    // Exactly one of the two divisibility directions can hold (a_i != a_j),
    // so every unordered legal pair contributes exactly one arc.
    for (int i = 0; i < n; i++) {
        if (side[i] != 0) continue;
        for (int j = 0; j < n; j++) {
            if (side[j] != 1) continue;
            if (a[j] % a[i] == 0 && om[j] == om[i] + 1)
                addEdge(i, j, BIGCAP, c[i] * c[j]);
            else if (a[i] % a[j] == 0 && om[i] == om[j] + 1)
                addEdge(i, j, BIGCAP, c[i] * c[j]);
        }
    }

    ll totalVal = 0, pairs = 0;
    while (true) {
        for (int i = 0; i <= T; i++) { dist_[i] = NEG; inq[i] = false; preNode[i] = -1; preEdge[i] = -1; }
        deque<int> q;
        dist_[S] = 0; q.push_back(S); inq[S] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop_front(); inq[u] = false;
            for (int e = head[u]; e != -1; e = nxt[e]) {
                if (cap[e] <= 0) continue;
                int v = to[e];
                ll nd = dist_[u] + cst[e];
                if (nd > dist_[v]) {
                    dist_[v] = nd; preNode[v] = u; preEdge[v] = e;
                    if (!inq[v]) {
                        inq[v] = true;
                        if (!q.empty() && nd > dist_[q.front()]) q.push_front(v);
                        else q.push_back(v);
                    }
                }
            }
        }
        if (dist_[T] == NEG) break;                     // no augmenting path left
        int f = BIGCAP;
        for (int v = T; v != S; v = preNode[v]) f = min(f, cap[preEdge[v]]);
        ll p = dist_[T];
        int take;
        if (p >= 0) {
            take = f;
            totalVal += p * (ll)take;
            pairs += take;
        } else {
            ll afford = totalVal / (-p);                // units still affordable
            ll k = min((ll)f, afford);
            take = (int)k;
            if (take <= 0) break;                       // cannot afford one unit
            totalVal += p * (ll)take;
            pairs += take;
        }
        for (int v = T; v != S; v = preNode[v]) {
            cap[preEdge[v]] -= take;
            cap[preEdge[v] ^ 1] += take;
        }
        if (p < 0 && take < f) break;                   // budget gone, later paths worse
    }
    printf("%lld\n", pairs);
    return 0;
}
