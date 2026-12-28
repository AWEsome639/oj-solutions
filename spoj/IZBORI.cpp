#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

/*
    IZBORI - D'Hondt parliament seats with a 5% threshold.

    For a fixed final vote vector, allocating seats is equivalent to sorting
    all pairs (party i, divisor j >= 1) by quotient V[i]/j descending,
    breaking ties by smaller party index (and smaller j inside a party),
    and taking the first M pairs.

    Maximum seats of party p:
        Seats of p are monotone non-decreasing in V[p] and monotone
        non-increasing in every other V[i], so the optimum is obtained by
        giving all remaining votes to p and simulating.

    Minimum seats of party p (only parties with tallied votes >= 5% need DP;
        a party below the threshold can simply be erased by giving it nothing):
        Party p wins at least k+1 seats iff pair (p, k+1) is among the top M.
        Let a = V[p], b = k+1.  For another surviving party i, the number of
        its pairs that rank before (p, k+1) is
            floor((b*V[i] + d_i) / a),   d_i = 0 if i < p, else -1.
        Party p gets at most k seats iff the total number of such pairs over
        all other parties is at least M-k (party p's own first k pairs are
        already counted by the remaining M-k seats).
        With all remaining votes distributed among other parties, total votes
        there are U = V - V[p].  We must pick V[i] >= v[i] to maximize the
        sum of contributions.  For party i, obtaining at least g >= 1 pairs
        needs V[i] >= max(max(v[i], T), ceil((g*a - d_i)/b)) votes, where
        T = ceil(V/20); g = 0 costs v[i] (party left below threshold or kept
        at its tallied votes).  A knapsack DP over the number of pairs
        (target M-k <= 200) computes the minimum votes needed for at least
        M-k pairs; feasible iff it is <= U (extra votes can always be dumped
        on an active party and only increase its contribution).

        A necessary condition from summing the floor upper bounds gives
            k >= ceil(((M+1)*V[p] - V) / V).
        We test that bound first, then binary search above it.

    Complexity: at most 20 parties can already satisfy the threshold.
    Each feasibility check is O(N * M^2); binary search adds a log M factor
    only when the lower bound does not already succeed.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int64 V;
    int N, M;

    while (cin >> V >> N >> M) {
        vector<int64> init(N);
        bool complete = true;
        for (int i = 0; i < N; ++i) {
            if (!(cin >> init[i])) {
                complete = false;
                break;
            }
        }
        if (!complete) break;

        int64 tallied = 0;
        for (int i = 0; i < N; ++i) tallied += init[i];
        int64 remaining = V - tallied;

        // A party survives iff votes >= 5% of V, i.e. 20 * votes >= V.
        const int64 T = (V + 19) / 20;

        auto simulate = [&](const vector<int64>& votes) -> vector<int> {
            vector<int> seats(N, 0);
            vector<char> alive(N, 0);
            for (int i = 0; i < N; ++i) {
                alive[i] = ((i128)votes[i] * 20 >= (i128)V);
            }
            for (int s = 0; s < M; ++s) {
                int best = -1;
                for (int i = 0; i < N; ++i) {
                    if (!alive[i]) continue;
                    if (best == -1) {
                        best = i;
                        continue;
                    }
                    // Compare votes[i]/(seats[i]+1) with votes[best]/(seats[best]+1).
                    i128 lhs = (i128)votes[i] * (seats[best] + 1);
                    i128 rhs = (i128)votes[best] * (seats[i] + 1);
                    if (lhs > rhs || (lhs == rhs && i < best)) best = i;
                }
                if (best == -1) break;
                ++seats[best];
            }
            return seats;
        };

        vector<int> maxSeats(N, 0), minSeats(N, 0);

        if (N == 1) {
            // All V votes (and all M seats) belong to the only party.
            maxSeats[0] = minSeats[0] = M;
        } else {
            // ---------- maximum seats ----------
            for (int p = 0; p < N; ++p) {
                vector<int64> votes = init;
                votes[p] += remaining;
                vector<int> s = simulate(votes);
                maxSeats[p] = s[p];
            }

            // ---------- minimum seats ----------
            auto canAtMost = [&](int p, int k) -> bool {
                const int64 a = init[p];
                if (a < T) return true;  // can be erased by giving it no more votes
                const int b = k + 1;
                const int target = M - k;
                if (target <= 0) return true;

                const int64 U = V - a;
                const int64 INF = (1LL << 60);

                vector<int64> dp(target + 1, INF), ndp(target + 1, INF);
                vector<int64> cost(target + 1, 0);
                dp[0] = 0;

                int64 remainingBase = 0;
                for (int i = 0; i < N; ++i) {
                    if (i != p) remainingBase += init[i];
                }

                for (int i = 0; i < N; ++i) {
                    if (i == p) continue;
                    const int64 vi = init[i];
                    const int64 Li = max(vi, T);
                    const int d = (i < p) ? 0 : -1;

                    cost[0] = vi;
                    for (int g = 1; g <= target; ++g) {
                        // Smallest V with floor((b*V + d)/a) >= g.
                        int64 num = (int64)g * a - d;
                        int64 val = (num + b - 1) / b;
                        if (val < Li) val = Li;
                        cost[g] = val;
                    }

                    // ndp[j] = min over g in [0..j] of dp[j-g] + cost[g].
                    for (int j = 0; j <= target; ++j) {
                        int64 bestv = dp[j] + cost[0];
                        for (int g = 1; g <= j; ++g) {
                            int64 cand = dp[j - g] + cost[g];
                            if (cand < bestv) bestv = cand;
                        }
                        ndp[j] = bestv;
                    }
                    dp.swap(ndp);
                    remainingBase -= vi;

                    // Already enough pairs using processed parties; the rest can
                    // be kept at their tallied votes and any extra votes dumped.
                    if (dp[target] + remainingBase <= U) return true;
                }
                return dp[target] <= U;
            };

            for (int p = 0; p < N; ++p) {
                if (init[p] < T) {
                    minSeats[p] = 0;
                    continue;
                }
                const int64 a = init[p];
                int64 num = (int64)(M + 1) * a - V;
                int k1 = 0;
                if (num > 0) k1 = (int)((num + V - 1) / V);
                if (k1 > M) k1 = M;

                if (canAtMost(p, k1)) {
                    minSeats[p] = k1;
                } else {
                    int lo = k1 + 1, hi = M;  // k = M is always feasible (target 0)
                    while (lo < hi) {
                        int mid = lo + (hi - lo) / 2;
                        if (canAtMost(p, mid)) hi = mid;
                        else lo = mid + 1;
                    }
                    minSeats[p] = lo;
                }
            }
        }

        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << maxSeats[i];
        }
        cout << '\n';
        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << minSeats[i];
        }
        cout << '\n';
    }
    return 0;
}
