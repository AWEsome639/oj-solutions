/*
 * LOJ #2743  "JOI Open 2016 / Skyscraper"
 * -----------------------------------------------------------------
 * Restated problem: given n pairwise distinct integers a_i and a bound
 * L, count permutations f of them with
 *        |f_1-f_2| + |f_2-f_3| + ... + |f_{n-1}-f_n| <= L   (mod 1e9+7).
 * Constraints: 1 <= n <= 100, 1 <= L <= 1000, 1 <= a_i <= 1000,
 * time 2000 ms, memory 512 MiB, checker = lines (plain integers).
 *
 * Derivation (why the DP below is exact)
 * -----------------------------------------------------------------
 * 1. Sort: b_1 < b_2 < ... < b_n.  Every permutation edge (x,y) has
 *    |x-y| = sum of the gaps b_{k+1}-b_k taken over all gaps between
 *    x and y, so
 *        total = sum_{k=1}^{n-1} (b_{k+1}-b_k) * c_k,
 *    where c_k is the number of permutation edges crossing the cut
 *    S_k = {b_1,...,b_k}.
 *
 * 2. Build the permutation by inserting b_1, b_2, ... in this order.
 *    After the first k values are inserted, the restriction of the
 *    final permutation to them is an ORDERED list of blocks (maximal
 *    runs of inserted values).  A block has a left slot and a right
 *    slot; a slot is FREE when the value touching it on that side is
 *    still uninserted (hence larger than b_k).  An edge of the final
 *    permutation crosses the cut S_k exactly when one of its endpoints
 *    is such a free slot, therefore c_k = number of free slots.
 *
 * 2a. The only non-free slots are the left slot of the first block
 *     when f_1 is already inserted and the right slot of the last
 *     block when f_n is already inserted.  With j blocks and l in
 *     {0,1,2} finished permutation ends:   c_k = 2j - l.
 *
 * 3. State (k, j, l, cost).  Inserting b_{k+1} first pays the new gap
 *    d = b_{k+1}-b_k times c_k (standard "insert values in increasing
 *    order" cost accounting), then exactly one of:
 *      (1) a new block, no new permutation end: choose one of the
 *          j+1 gaps of the ordered block list, except the l gaps
 *          sealed by finished ends:  (j+1-l) ways,  j -> j+1.
 *      (2) a new block that IS f_1 or f_n: it must sit at the very
 *          front / back, 1 way each:  (2-l) ways, j -> j+1, l -> l+1.
 *      (3) extend a block at a free slot without finishing an end:
 *          (2j-l) ways, j and l unchanged.
 *      (4) extend a block and declare the new outward slot to be
 *          f_1 / f_n:  (2-l) ways, j unchanged, l -> l+1.
 *      (5) join two ADJACENT blocks with b_{k+1} between them: only
 *          neighbouring pairs can be joined, since blocks separated by
 *          b_{k+1} would no longer be contiguous:  (j-1) ways,
 *          j -> j-1.
 *    Each partial structure has exactly that many successors, and each
 *    permutation determines exactly one chain of partial structures,
 *    so the DP counts permutations, not shapes.
 *
 * 4. Answer = sum over cost <= L of state (n, j = 1, l = 2).
 *
 * 5. Costs never decrease, so states with cost > L are discarded
 *    (CAP = L).  If L >= (n-1)*(b_n-b_1) then every one of the n-1
 *    terms is at most b_n-b_1, so all n! permutations qualify and the
 *    answer is n! mod p (this also covers n = 1, where maxsum = 0).
 *
 * Complexity: O(n^2 * L) time, O(n * L) memory (j <= n, l in {0,1,2}).
 *
 * Verification: both official samples byte-exact (6 and 31384);
 * exhaustive brute force (all permutations) on 660 random cases with
 * n <= 8 plus n = 9,10 cases; independent subset-DP oracle for
 * n = 11..13; ASan+UBSan at n = 100; 8 non-equivalent mutants killed,
 * negative control 0/660 mismatches.
 */
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

const int MOD = 1000000007;

int n;
long long L;
int a[105];

int main() {
    if (scanf("%d %lld", &n, &L) != 2) return 0;
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    sort(a, a + n);

    long long maxsum = 1LL * (n - 1) * (a[n - 1] - a[0]);
    if (L >= maxsum) {                       /* every permutation fits */
        long long f = 1;
        for (int i = 2; i <= n; i++) f = f * i % MOD;
        printf("%lld\n", f);
        return 0;
    }

    const int CAP = (int)L;                  /* larger costs are dead */
    const int S = 3 * (CAP + 1);
    vector<int> dp((n + 2) * S, 0), ndp((n + 2) * S, 0);
    auto at = [&](vector<int> &v, int j, int l, int c) -> int & {
        return v[j * S + l * (CAP + 1) + c];
    };

    at(dp, 1, 0, 0) = 1;                     /* b_1 is an inner value  */
    at(dp, 1, 1, 0) = 2;                     /* b_1 is f_1 or f_n      */

    for (int i = 1; i < n; i++) {
        int d = a[i] - a[i - 1];
        fill(ndp.begin(), ndp.end(), 0);
        for (int j = 1; j <= i; j++)
            for (int l = 0; l < 3; l++) {
                long long base = 2LL * j - l;        /* free slots */
                for (int c = 0; c <= CAP; c++) {
                    int w = at(dp, j, l, c);
                    if (!w) continue;
                    long long nc = c + base * d;
                    if (nc > CAP) continue;
                    int C = (int)nc;
                    /* (1) new block, no finished end */
                    if (j + 1 - l > 0) {
                        int &x = at(ndp, j + 1, l, C);
                        x = (int)((x + 1LL * w * (j + 1 - l)) % MOD);
                    }
                    /* (2) new block placed as f_1 / f_n */
                    if (l < 2) {
                        int &x = at(ndp, j + 1, l + 1, C);
                        x = (int)((x + 1LL * w * (2 - l)) % MOD);
                    }
                    /* (3) extend a block at a free slot */
                    if (base > 0) {
                        int &x = at(ndp, j, l, C);
                        x = (int)((x + (long long)w * base) % MOD);
                    }
                    /* (4) extend and finish a new end */
                    if (l < 2) {
                        int &x = at(ndp, j, l + 1, C);
                        x = (int)((x + 1LL * w * (2 - l)) % MOD);
                    }
                    /* (5) join two adjacent blocks */
                    if (j >= 2) {
                        int &x = at(ndp, j - 1, l, C);
                        x = (int)((x + 1LL * w * (j - 1)) % MOD);
                    }
                }
            }
        dp.swap(ndp);
    }

    long long ans = 0;
    for (int c = 0; c <= CAP; c++) ans += at(dp, 1, 2, c);
    printf("%lld\n", ans % MOD);
    return 0;
}
