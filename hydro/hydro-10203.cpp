// Hydro 10203 = luogu P6186 [NOI Online #1 Advanced] Bubble Sort.
//
// Statement: p is a permutation of 1..n.  m operations:
//   type 1 (x): swap p[x] and p[x+1]        (1 <= x < n)
//   type 2 (k): print the inversion count of the current permutation after
//               running k rounds of this exact bubble pass:
//                   for i = 1 .. n-1: if p[i] > p[i+1] swap(p[i], p[i+1])
// Constraints: 2 <= n, m <= 2e5, k < 2^31.
//
// ---------------------------------------------------------------------------
// Derivation.
//
// For a value v let      c[v] = #{ u : u is placed BEFORE v and u > v },
// i.e. the number of inversions whose right (smaller) end is v.  Then
// inversion_count = sum_v c[v].
//
// Lemma.  One bubble round (left to right, swap when p[i] > p[i+1]) replaces
// the multiset { c[v] } by { max(c[v]-1, 0) }.
// Why: an element with c[v] > 0 has a greater element somewhere before it;
// during the pass it moves left exactly one position, crossing exactly one
// greater element, and cannot move left again in the same pass (the scan index
// only moves right).  An element with c[v] = 0 is a prefix maximum, so nothing
// greater ever stands directly before it and it never moves left.  Each
// adjacent swap removes exactly one inversion and the left-moving (smaller)
// element loses exactly one greater predecessor; no element ever gains a new
// greater predecessor during the pass.  Hence every positive c drops by one
// and every zero c stays zero.  Applying the lemma k times:
//
//          answer(k) = sum_v max(c[v] - k, 0).                            (1)
//
// Keep the histogram of c over its domain [0, n-1]:
//   cnt[t] = number of values v with c[v] = t,   sumc[t] = cnt[t] * t.
// Two Fenwick trees over t return, in O(log n),
//   A(k) = sum_{t>k} cnt[t]  (cntBit),   B(k) = sum_{t>k} t*cnt[t]  (sumBit),
// so (1) becomes  answer(k) = B(k) - k*A(k).  Answers need 64 bits: the
// maximum is n(n-1)/2 = 19999900000 for n = 2e5, far above 2^31-1, so every
// accumulation below is long long.
//
// Initial c: scan left to right, c[p[i]] = (i-1) - #{previous values <= p[i]},
// the latter from a Fenwick tree over the value domain.
//
// Swap p[x]=a, p[x+1]=b.  Only the order of the pair (a,b) changes:
//   a < b :  a gains the greater predecessor b  ->  c[a] += 1
//   a > b :  b loses the greater predecessor a  ->  c[b] -= 1
// (c is indexed by VALUE, so no element bookkeeping is needed: move one unit
// between histogram buckets and swap p[x], p[x+1]).
//
// Complexity O((n + m) log n) time, O(n) memory, all loops iterative.

#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXN = 200005;
static int n, m;
static int p[MAXN];
static int c[MAXN];
static int vbit[MAXN];         // Fenwick over values, used once to build c
static int cntBit[MAXN];       // Fenwick over histogram counts
static long long sumBit[MAXN]; // Fenwick over histogram weighted sums
static long long totalSum;     // sum of all c[v], kept incrementally
static int posCnt;             // #{ v : c[v] > 0 }

static void vadd(int i) { for (; i <= n; i += i & -i) ++vbit[i]; }
static int vsum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += vbit[i]; return s; }

// add dc to cnt[t] and dc*t to sumc[t]; bucket 0 is never queried so it is
// kept only in totalSum/posCnt, not in the trees.
static void hadd(int t, int dc) {
    if (t <= 0) return;
    for (int i = t; i <= n; i += i & -i) { cntBit[i] += dc; sumBit[i] += (long long)dc * t; }
}
static int hcnt(int t) { int s = 0; for (; t > 0; t -= t & -t) s += cntBit[t]; return s; }
static long long hsum(int t) { long long s = 0; for (; t > 0; t -= t & -t) s += sumBit[t]; return s; }

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &p[i]);

    for (int i = 1; i <= n; ++i) {
        int le = vsum(p[i]);              // previous values <= p[i]
        c[p[i]] = (i - 1) - le;           // previous values > p[i]
        vadd(p[i]);
    }
    for (int v = 1; v <= n; ++v) {
        totalSum += c[v];
        if (c[v] > 0) { hadd(c[v], 1); ++posCnt; }
    }

    while (m--) {
        int t, x;
        scanf("%d %d", &t, &x);
        if (t == 1) {
            int a = p[x], b = p[x + 1];
            if (a < b) {                  // c[a] += 1  (<= n-1 stays in range)
                if (c[a] > 0) hadd(c[a], -1);
                ++c[a];
                hadd(c[a], 1);
                if (c[a] == 1) ++posCnt;
                ++totalSum;
            } else {                      // a > b, so c[b] >= 1: c[b] -= 1
                hadd(c[b], -1);
                --c[b];
                if (c[b] > 0) hadd(c[b], 1);
                else --posCnt;
                --totalSum;
            }
            swap(p[x], p[x + 1]);
        } else {
            long long ans;
            if (x >= n) ans = 0;          // all c[v] <= n-1 <= x
            else {
                int leCnt = hcnt(x);
                long long leSum = hsum(x);
                ans = (totalSum - leSum) - (long long)x * (posCnt - leCnt);
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}
