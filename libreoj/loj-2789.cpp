// LOJ 2789 "CEOI2015 Day2 Ice Hockey World Championship"
// Problem: given n <= 40 prices p_i <= 1e16 and budget M <= 1e18,
// count subsets S with sum_{i in S} p_i <= M.  Answer <= 2^40.
//
// Algorithm: meet in the middle (halve the items).
//   Let the two halves be L and R.  Every subset of all items splits uniquely
//   into (subset of L, subset of R).  Enumerate every subset sum of each half
//   that is <= M (pruning is safe: prices are positive, so a partial sum
//   already above M can never fall back below M).  Sort the sums of R.  For
//   each sum a of L, the number of sums b of R with a + b <= M is exactly
//   upper_bound(R, M - a) - begin(R); summing this over all a counts every
//   feasible subset exactly once (bijection between subsets and (a,b) pairs).
//
// Complexity: O(2^(n/2) * log 2^(n/2)) time, O(2^(n/2)) memory.
//   n = 40 -> at most 2^20 = 1048576 sums per half.
// Overflow: max total price 40 * 1e16 = 4e17 < 9.22e18 (fits signed 64-bit);
//   answer <= 2^40 fits signed 64-bit too (we still print unsigned long long).
//
// Subtask coverage (CEOI2015 groups):
//   N <= 10 (M <= 1e6)  : same algorithm trivially (2^5 per half).
//   N <= 20 (M <= 1e18) : same algorithm (2^10 per half).
//   N <= 40 (M <= 1e6 / M <= 1e18) : full meet in the middle.
//
// ASCII only, C++14.

#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

int main() {
    int n = 0;
    long long M = 0;
    if (scanf("%d %lld", &n, &M) != 2) return 0;
    if (n < 0 || n > 40) return 0;
    std::vector<long long> p(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%lld", &p[i]) != 1) return 0;
    }

    int n1 = n / 2;          // first half size: <= 20
    int n2 = n - n1;         // second half size: <= 20

    std::vector<long long> A;  // all feasible subset sums of the first half
    std::vector<long long> B;  // all feasible subset sums of the second half
    A.reserve((size_t)1 << n1);
    B.reserve((size_t)1 << n2);
    A.push_back(0);
    B.push_back(0);

    // Iterative doubling enumeration with pruning (sum > M is discarded).
    for (int i = 0; i < n1; ++i) {
        int sz = (int)A.size();
        long long add = p[i];
        for (int j = 0; j < sz; ++j) {
            long long v = A[j] + add;
            if (v <= M) A.push_back(v);
        }
    }
    for (int i = n1; i < n; ++i) {
        int sz = (int)B.size();
        long long add = p[i];
        for (int j = 0; j < sz; ++j) {
            long long v = B[j] + add;
            if (v <= M) B.push_back(v);
        }
    }

    std::sort(B.begin(), B.end());

    unsigned long long ans = 0;
    for (size_t i = 0; i < A.size(); ++i) {
        long long rem = M - A[i];          // >= 0 because A[i] <= M
        ans += (unsigned long long)(std::upper_bound(B.begin(), B.end(), rem) - B.begin());
    }

    printf("%llu\n", ans);
    return 0;
}
