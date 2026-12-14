// bzoj#P4221 JOI2012 kangaroo
// A final state is a set of pairs (kangaroo i inside bag of j) that cannot be
// extended: a maximal bipartite matching of the graph  i -> j  iff  A_i < B_j.
//
// Bags sorted by B descending give indices 1..n.  Item i can use exactly the bags
// 1..c_i with c_i = #{bags j : B_j > A_i} (nested prefixes, a chain graph).
//
// Sweep bags k = n down to 1.  Every bag >= k is already decided, so a still free
// item with cap >= k can be put into any remaining bag (its cap only limits the
// largest index).  Hence the pool of free items grows and never dies.
//   * If bag k stays empty, no free item with cap >= k may remain at the end.
//   * Once a bag nu was left empty, all free items with cap >= nu must be matched;
//     every item that joins later has cap < nu and is unconstrained.
// So the state is (p, q): p free items that must be matched, q that may stay free.
//   fill bag k from p      -> p-1, p ways        fill from q -> q-1, q ways
//   leave bag k empty      -> (p+q, 0)           (everything becomes mandatory)
// Items with cap = k join q when the sweep reaches k.  Answer = sum of states
// with p = 0 after bag 1 (a state with p > 0 has an empty bag it could still fill).
// O(n^3) time, O(n^2) memory.
#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;
static const long long MOD = 1000000007LL;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> A(n), Bs(n);
    for (int i = 0; i < n; i++) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        A[i] = a; Bs[i] = b;
    }
    sort(Bs.begin(), Bs.end());
    vector<int> cnt(n + 1, 0);          // cnt[k] = number of items with cap == k
    for (int i = 0; i < n; i++) {
        int cap = (int)(Bs.end() - upper_bound(Bs.begin(), Bs.end(), A[i]));
        cnt[cap]++;
    }

    vector<vector<long long> > dp(n + 1, vector<long long>(n + 1, 0)), nd;
    dp[0][0] = 1;
    for (int k = n; k >= 1; k--) {
        // items whose cap equals k become available for this and every later bag
        if (cnt[k]) {
            nd.assign(n + 1, vector<long long>(n + 1, 0));
            for (int p = 0; p <= n; p++)
                for (int q = 0; p + q + cnt[k] <= n; q++)
                    if (dp[p][q]) nd[p][q + cnt[k]] = (nd[p][q + cnt[k]] + dp[p][q]) % MOD;
            dp.swap(nd);
        }
        nd.assign(n + 1, vector<long long>(n + 1, 0));
        for (int p = 0; p <= n; p++) {
            for (int q = 0; p + q <= n; q++) {
                long long cur = dp[p][q];
                if (!cur) continue;
                if (p > 0) {                                   // fill bag k with a mandatory item
                    nd[p - 1][q] = (nd[p - 1][q] + cur * p) % MOD;
                }
                if (q > 0) {                                   // fill bag k with a free item
                    nd[p][q - 1] = (nd[p][q - 1] + cur * q) % MOD;
                }
                nd[p + q][0] = (nd[p + q][0] + cur) % MOD;     // leave bag k empty
            }
        }
        dp.swap(nd);
    }
    long long ans = 0;
    for (int q = 0; q <= n; q++) ans = (ans + dp[0][q]) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
