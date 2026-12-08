// LOJ 2604 / NOIP2012 "Driving Trip"
//
// ------------------------------------------------------------------
// Problem model
// ------------------------------------------------------------------
// Cities 1..n, city i has altitude h[i] (all distinct). From city i you may
// only drive to a city j > i (strictly "east"). Distance d(i,j)=|h[i]-h[j]|.
// The pair (nearest, 2nd nearest) of a city i is defined over the set of
// cities strictly east of i, ordered by (distance, altitude) with a smaller
// distance first and, on equal distance, the LOWER altitude first.  (The
// statement says: equal distance -> the one with lower altitude is closer.)
// B always picks the nearest such city; A always picks the 2nd nearest.
// Rides alternate A, B, A, B, ...  A ride that cannot be made (not enough
// candidate cities / would exceed the budget X) ends the trip.
//
// ------------------------------------------------------------------
// Step 1: nearest / 2nd nearest in O(n log n)
// ------------------------------------------------------------------
// Sweep i from n down to 1, maintaining a std::set of the altitudes of the
// cities that are strictly east of i.  Before inserting city i, the set holds
// exactly {i+1,...,n}.  The k-th nearest neighbour by altitude is always among
// the two predecessors and the two successors of h[i] in this sorted order
// (a standard fact: the nearest must be adjacent, and the 2nd nearest is
// adjacent or one more step out).  We collect those <=4 cities, sort them by
// (distance, altitude) and take rank 0 (= B's target) and rank 1 (= A's).
//
// ------------------------------------------------------------------
// Step 2: answer a query by binary lifting over "rounds"
// ------------------------------------------------------------------
// A "round" = one A move immediately followed by one B move.  Define
//   up[0][i] = bTo[ aTo[i] ]  (0 when a full round is impossible)
//   sa[0][i] = dist(i, aTo[i])            (A's part of that round)
//   sb[0][i] = dist(aTo[i], bTo[aTo[i]])  (B's part)
// and double it: a block of 2^k rounds is two consecutive blocks of 2^(k-1).
// Like every other displacement in this problem, a round strictly increases
// the city index (aTo[i] > i, bTo[j] > j), so the number of rounds is at most
// n/2 and 2^17 > n/2 layers suffice (we allocate 18).
//
// For a query (s, X): greedily take the largest 2^k block whose total cost
// still fits into the remaining budget, largest k first.  Because the prefix
// cost of t rounds is strictly increasing in t and non-negative, the greedy
// binary representation gives the maximal number of complete rounds.  After
// that we are at the start of an A turn; we take one final A move if it fits
// (then B cannot follow, otherwise one more complete round would have fit).
//
// ------------------------------------------------------------------
// Step 3: the "best starting city" question
// ------------------------------------------------------------------
// Compare a1/b1 with a2/b2 by cross multiplication (b == 0 means +infinity,
// and two infinities compare equal).  Distances are bounded by X0 <= 1e9, so
// all products fit comfortably in 128 bits; we use __int128 anyway.
// Ties are broken by the larger altitude, as required.
//
// Complexity: O((n + m) log n) time, O(n log n) memory.
// ------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <utility>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 100005;
static const int K = 18;   /* 2^17 = 131072 > n/2 */

int n, m;
long long h[MAXN];
int aTo[MAXN];             /* A's destination (2nd nearest eastward), 0 = none */
int bTo[MAXN];             /* B's destination (nearest eastward), 0 = none */
long long aDis[MAXN];
long long bDis[MAXN];

int up[K][MAXN];
long long sumA[K][MAXN];
long long sumB[K][MAXN];

struct Cand {
    long long d;
    long long hh;
    int idx;
};

static bool candLess(const Cand &x, const Cand &y) {
    if (x.d != y.d) return x.d < y.d;
    return x.hh < y.hh;     /* equal distance -> lower altitude is closer */
}

static void buildTransitions(void) {
    set< pair<long long, int> > S;   /* (altitude, city id) of cities east of i */
    vector<Cand> cand;
    cand.reserve(4);

    for (int i = n; i >= 1; --i) {
        cand.clear();
        set< pair<long long, int> >::iterator it =
            S.lower_bound(make_pair(h[i], i));
        /* up to two predecessors */
        if (it != S.begin()) {
            set< pair<long long, int> >::iterator p = it;
            --p;
            Cand c;
            c.d = h[i] - p->first;
            c.hh = p->first;
            c.idx = p->second;
            cand.push_back(c);
            if (p != S.begin()) {
                --p;
                c.d = h[i] - p->first;
                c.hh = p->first;
                c.idx = p->second;
                cand.push_back(c);
            }
        }
        /* up to two successors */
        if (it != S.end()) {
            Cand c;
            c.d = it->first - h[i];
            c.hh = it->first;
            c.idx = it->second;
            cand.push_back(c);
            set< pair<long long, int> >::iterator q = it;
            ++q;
            if (q != S.end()) {
                c.d = q->first - h[i];
                c.hh = q->first;
                c.idx = q->second;
                cand.push_back(c);
            }
        }
        sort(cand.begin(), cand.end(), candLess);
        if (cand.size() >= 1) {
            bTo[i] = cand[0].idx;
            bDis[i] = cand[0].d;
        } else {
            bTo[i] = 0;
            bDis[i] = 0;
        }
        if (cand.size() >= 2) {
            aTo[i] = cand[1].idx;
            aDis[i] = cand[1].d;
        } else {
            aTo[i] = 0;
            aDis[i] = 0;
        }
        S.insert(make_pair(h[i], i));
    }
}

static void buildLifting(void) {
    for (int i = 1; i <= n; ++i) {
        up[0][i] = 0;
        sumA[0][i] = 0;
        sumB[0][i] = 0;
        if (aTo[i] != 0 && bTo[aTo[i]] != 0) {
            up[0][i] = bTo[aTo[i]];
            sumA[0][i] = aDis[i];
            sumB[0][i] = bDis[aTo[i]];
        }
    }
    for (int k = 1; k < K; ++k) {
        for (int i = 1; i <= n; ++i) {
            int mid = up[k - 1][i];
            if (mid != 0) {
                up[k][i] = up[k - 1][mid];
                sumA[k][i] = sumA[k - 1][i] + sumA[k - 1][mid];
                sumB[k][i] = sumB[k - 1][i] + sumB[k - 1][mid];
            } else {
                up[k][i] = 0;
                sumA[k][i] = 0;
                sumB[k][i] = 0;
            }
        }
    }
}

/* Simulate the trip from s with budget X; report A's and B's total mileage. */
static void simulate(int s, long long X, long long &outA, long long &outB) {
    long long A = 0, B = 0;
    long long rem = X;
    int cur = s;
    for (int k = K - 1; k >= 0; --k) {
        int nx = up[k][cur];
        if (nx != 0) {
            long long cost = sumA[k][cur] + sumB[k][cur];
            if (cost <= rem) {
                rem -= cost;
                A += sumA[k][cur];
                B += sumB[k][cur];
                cur = nx;
            }
        }
    }
    /* one trailing A move (B cannot follow, see the comment block above) */
    if (aTo[cur] != 0 && aDis[cur] <= rem) {
        A += aDis[cur];
    }
    outA = A;
    outB = B;
}

/* Is starting city x strictly better than starting city y for budget X0? */
static bool strictlyBetter(int x, int y, long long X0) {
    long long ax, bx, ay, by;
    simulate(x, X0, ax, bx);
    simulate(y, X0, ay, by);
    if (bx == 0 && by == 0) return h[x] > h[y];   /* both +infinity: tie */
    if (bx == 0) return false;                    /* x infinite, y finite */
    if (by == 0) return true;                     /* x finite, y infinite */
    __int128 l = (__int128)ax * (__int128)by;
    __int128 r = (__int128)ay * (__int128)bx;
    if (l != r) return l < r;
    return h[x] > h[y];                           /* equal ratio: higher altitude */
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) {
        if (scanf("%lld", &h[i]) != 1) return 0;
    }
    long long X0;
    if (scanf("%lld", &X0) != 1) return 0;
    if (scanf("%d", &m) != 1) return 0;

    buildTransitions();
    buildLifting();

    int best = 1;
    for (int s = 2; s <= n; ++s) {
        if (strictlyBetter(s, best, X0)) best = s;
    }
    printf("%d\n", best);

    for (int q = 0; q < m; ++q) {
        int s;
        long long X;
        if (scanf("%d %lld", &s, &X) != 2) return 0;
        long long A, B;
        simulate(s, X, A, B);
        printf("%lld %lld\n", A, B);
    }
    return 0;
}
