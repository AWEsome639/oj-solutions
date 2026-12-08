// LibreOJ 3175 / IOI 2019 "Shoes" (arrangement of n pairs of shoes).
//
// Model
// -----
// 2n shoes in a row.  For every size the number of left shoes equals the
// number of right shoes (a valid final arrangement exists).  One adjacent
// swap costs 1.  Final arrangement: for every i, positions 2i and 2i+1 hold
// one left and one right shoe of the same size, left first.
//
// Greedy
// ------
// Keep the set of not-yet-fixed ("alive") positions.  Let p be the leftmost
// alive position; the first 2k positions are already fixed.  Two cases:
//
// (a) shoe at p is LEFT.  In any valid arrangement the even slot 2k must
//     hold a LEFT shoe, and every alive shoe sits at position >= p, so using
//     the shoe at p as the left slot is optimal (any other choice crosses it
//     for nothing).  Its partner is a RIGHT shoe of the same size; take the
//     first alive one after p, say q.  The partner moves left across the
//     between(p,q) alive shoes, so cost = between(p,q).
//
// (b) shoe at p is RIGHT.  Slot 2k still needs a LEFT shoe of the same size,
//     so the first alive LEFT shoe q of that size is pulled to slot 2k.  It
//     crosses the between(p,q) alive shoes and also crosses the right shoe
//     at p (which then sits at 2k+1), so cost = between(p,q) + 1.
//
// Both shoes of the chosen pair are now fixed; delete them from the alive
// set and repeat.
//
// Optimality of "first alive partner": partners of the same (size,side) are
// interchangeable.  If the partner used is not the first alive candidate q,
// then q is paired later with some left shoe p'; swapping the two partners
// (x-q paired now, p'-q' later) removes exactly one crossing, so the cost
// never increases.  The same exchange argument proves that fixing the
// leftmost alive shoe first is optimal.
//
// Complexity: O(n log n) time (Fenwick tree over alive positions), O(n) memory.
//
// Verified locally: official samples; exhaustive/random small cases against a
// brute-force "min over all valid target arrangements" oracle; random medium
// cases against an O(n^2) list simulation; closed forms L...LR...R =
// n(n-1)/2 and R...RL...L = n(n+1)/2 at n = 100000; ASan+UBSan on max input.
// Not submitted.

#include <cstdio>
#include <vector>

using namespace std;

const int MAXN = 100005;    // sizes  1..n
const int MAXM = 200005;    // positions 0..2n-1

static int n;
static int total;           // 2n
static int shoe[MAXM];      // size of the shoe at each position
static bool isLeft[MAXM];   // true  <=> left shoe
static bool alive[MAXM];

static vector<int> posL[MAXN];
static vector<int> posR[MAXN];
static int ptrL[MAXN], ptrR[MAXN];

static int bit[MAXM + 1];

static void bitAdd(int i, int v) {
    for (++i; i <= total; i += i & (-i)) bit[i] += v;
}

// number of alive positions in [0, i]
static int bitSum(int i) {
    int r = 0;
    for (++i; i > 0; i -= i & (-i)) r += bit[i];
    return r;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    total = 2 * n;
    for (int i = 0; i < total; ++i) {
        int v;
        scanf("%d", &v);
        shoe[i] = v < 0 ? -v : v;
        isLeft[i] = (v < 0);
    }
    // group positions by (size, side); input order keeps them increasing
    for (int i = 0; i < total; ++i) {
        int s = shoe[i];
        if (isLeft[i]) posL[s].push_back(i);
        else           posR[s].push_back(i);
        alive[i] = true;
        bitAdd(i, 1);
    }
    long long ans = 0;
    int p = 0;
    while (true) {
        while (p < total && !alive[p]) ++p;
        if (p >= total) break;
        int s = shoe[p];
        int q;
        int between;
        if (isLeft[p]) {
            // first alive right shoe of size s after p
            int &k = ptrR[s];
            while (k < (int)posR[s].size() && !alive[posR[s][k]]) ++k;
            q = posR[s][k];
            between = bitSum(q - 1) - bitSum(p);
            ans += between;
        } else {
            // first alive left shoe of size s after p
            int &k = ptrL[s];
            while (k < (int)posL[s].size() && !alive[posL[s][k]]) ++k;
            q = posL[s][k];
            between = bitSum(q - 1) - bitSum(p);
            ans += (long long)between + 1;
        }
        alive[p] = false;
        alive[q] = false;
        bitAdd(p, -1);
        bitAdd(q, -1);
    }
    printf("%lld\n", ans);
    return 0;
}
