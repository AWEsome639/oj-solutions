// LOJ #2757 "IOI Manju" (JOI 2014 Final, task T2) -- knapsack on box capacity
//
// Restatement: there are M buns, one per kind, with prices P_i.  There are N
// boxes; box j holds at most C_j buns and costs E_j.  Buy any subset of boxes,
// put some buns into the bought boxes (buns cannot be sold separately), and
// keep the rest.  The profit of one sold box is (sum of bun prices inside) -
// (box cost).  Maximise the total profit.
//
// Observation 1.  Fix the set S of bought boxes and let K = sum_{j in S} C_j.
// Then the best sale is to sell exactly min(K, M) of the most expensive buns.
// Proof: the total revenue depends only on the set of sold buns, not on how
// they are spread over boxes.  Any s unit-size buns fit into boxes whose total
// capacity is K (fill boxes one by one, each to its own C_j), so exactly the
// buns with the s largest prices should be sold.  Every price is positive, so
// using as much capacity as possible (s = min(K, M)) never hurts.  Hence the
// profit for S equals pref[min(K, M)] - sum_{j in S} E_j, where pref[t] is the
// sum of the t largest prices (pref[0] = 0).
//
// Observation 2.  Only min(K, M) matters, so a capacity larger than M is
// equivalent to M: min(M, a + c) = min(M, min(M, a) + c).  Let
//     dp[k] = maximum of (- sum of costs) over subsets of the processed boxes
//             whose total capacity, capped at M, is k   (k = 0..M).
// Initially dp[0] = 0 and dp[k] = -infinity for k > 0 (empty subset only).
// Adding box (C, E) maps k to nk = min(M, k + C) and subtracts E.  Since
// nk >= k for every k, iterating k downwards turns this into a correct 0/1
// knapsack: the state dp[nk] written in this round can only be read again by
// a strictly larger k in the same round, which the descending loop has already
// passed, so no box can be bought twice.  (For k = M the transition is a no-op
// because dp[M] - E < dp[M]; it is harmless.)
//
// The answer is max over all reachable k of dp[k] + pref[k].  k = 0 is always
// reachable with dp[0] = 0, which also covers the option of buying nothing.
// The maximisation over k is exact: every subset S is represented at k =
// min(M, sum C_j), and every reachable state corresponds to some subset by
// induction, so no candidate is invented and none is lost.
//
// Complexity: O(N*M) <= 500 * 10000 = 5e6 transitions, O(M) memory.  All
// arithmetic is exact 64-bit integer arithmetic (no floating point, no
// division, no modular inverse).

#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;

int main() {
    int M, N;
    if (scanf("%d %d", &M, &N) != 2) return 0;
    vector<int> p(M);
    for (int i = 0; i < M; ++i) {
        if (scanf("%d", &p[i]) != 1) return 0;
    }
    sort(p.rbegin(), p.rend());           // descending prices
    vector<long long> pref(M + 1, 0);
    for (int i = 1; i <= M; ++i) pref[i] = pref[i - 1] + p[i - 1];

    const long long NEG = -(1LL << 60);
    vector<long long> dp(M + 1, NEG);
    dp[0] = 0;
    for (int j = 0; j < N; ++j) {
        int c, e;
        if (scanf("%d %d", &c, &e) != 2) return 0;
        for (int k = M; k >= 0; --k) {
            if (dp[k] == NEG) continue;
            int nk = (k + c > M) ? M : (k + c);
            long long cand = dp[k] - (long long)e;
            if (cand > dp[nk]) dp[nk] = cand;
        }
    }

    long long ans = 0;
    for (int k = 0; k <= M; ++k) {
        if (dp[k] == NEG) continue;
        long long v = dp[k] + pref[k];
        if (v > ans) ans = v;
    }
    printf("%lld\n", ans);
    return 0;
}
