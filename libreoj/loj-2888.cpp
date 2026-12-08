// LibreOJ 2888 -- "Palembang Bridges" (APIO 2015)
//
// PROBLEM (full statement in loj2888_statement.md)
//   A river of width 1 separates two rows of buildings, both numbered
//   0..1e9; building x on side A faces building x on side B.  N people live
//   and work at given (side, building) pairs.  If home and office are on the
//   same side the distance is |S-T|.  Otherwise the trip is
//        |S - x| + 1 + |T - x|
//   where x is the position of the bridge that is used (all bridges are
//   perpendicular to the river).  We may build at most K bridges, K <= 2.
//   Minimize the sum of the N trip lengths.  Output one integer.
//
// ---------------------------------------------------------------------------
// 1. Reduction
//
//   Same-side people contribute a constant base = sum |S-T| and need no
//   bridge.  Only the M cross-river people matter.  Every one of them pays
//   the width 1 exactly once, so the answer is
//        base + M + (minimum of  sum_i (|S_i - x| + |T_i - x|) ).
//   For one bridge, the optimal x minimizes a sum of absolute deviations of
//   the 2M numbers {S_i, T_i}, hence x is any median of those 2M numbers
//   (all coordinates are integers, so an integer median exists and bridges
//   connect integer-numbered buildings).
//
//   For two bridges the people split into two groups; a group served by one
//   bridge is again minimized by the median of its own 2*|group| numbers.
//   Conversely, for any two bridges, assigning each person to the nearer
//   bridge gives a partition whose cost is at least the sum of the two groups'
//   median costs, and for any partition its median bridges cost at most the
//   partition value; hence
//        OPT(K<=2) = min over partitions ( medcost(G1) + medcost(G2) ).
//   (Using one bridge is the partition with an empty group.)
//
// 2. Sorting the cross-river people
//
//   Sort the pairs by S_i + T_i.  CLAIM: there is an optimal two-bridge
//   solution whose partition is a prefix/suffix split of this order.
//   Proof sketch (exchange argument): take an optimal pair of bridge
//   positions x1 <= x2 and two people i, j with S_i+T_i <= S_j+T_j that are
//   assigned to x2 and x1 respectively; swapping their bridges never
//   increases the total.  The function f_i(x) = |S_i-x|+|T_i-x| is convex,
//   flat on [min(S_i,T_i), max(S_i,T_i)], and for points outside that flat
//   part the difference f_i(x1)-f_i(x2) is a non-increasing function of
//   S_i+T_i; the same holds for j, and monotonicity yields the swap
//   inequality.  Repeating swaps removes all crossings, leaving a prefix of
//   the sorted order on one bridge and a suffix on the other.
//   (Independently verified by exhaustive partition enumeration on 3000
//   random instances with up to 7 cross-river people; see loj2888_verify.md.)
//
// 3. Prefix/suffix median costs
//
//   Process the sorted pairs left to right, inserting S_i and T_i into a
//   median data structure (max-heap for the lower half, min-heap for the
//   upper half, plus the two half-sums).  cost() = sum |v - median| is
//   maintained in O(log M) per insertion, giving pre[k] = cost of the first
//   k pairs.  Running the same scan from the right gives suf[k] = cost of
//   the last k pairs.  Then
//        best2 = min_{0 <= k <= M} pre[k] + suf[M-k].
//   The answer is base + M + (K == 1 ? pre-all : min(best1, best2)).
//
// 4. Complexity
//
//   O(N log N) time and O(N) memory.  Every quantity fits in long long:
//   at most 1e5 people * (2e9 + 1) < 2.1e14.
//
// 5. Implementation notes
//
//   Standard input/output, no file IO, no floating point.  The median heaps
//   keep |lower| == |upper| or |lower| == |upper| + 1; the median is the top
//   of the lower heap.  Empty group costs 0.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Maintains a multiset of integers and the sum of |v - median|.
struct MedianCost {
    priority_queue<ll> low;                             // max-heap, lower half
    priority_queue<ll, vector<ll>, greater<ll> > high;  // min-heap, upper half
    ll sumLow, sumHigh;

    MedianCost() : sumLow(0), sumHigh(0) {}

    void add(ll v) {
        if (low.empty() || v <= low.top()) {
            low.push(v);
            sumLow += v;
        } else {
            high.push(v);
            sumHigh += v;
        }
        if ((int)low.size() > (int)high.size() + 1) {
            ll x = low.top();
            low.pop();
            sumLow -= x;
            high.push(x);
            sumHigh += x;
        } else if (low.size() < high.size()) {
            ll x = high.top();
            high.pop();
            sumHigh -= x;
            low.push(x);
            sumLow += x;
        }
    }

    ll cost() const {
        if (low.empty()) return 0;
        ll med = low.top();
        return med * (ll)low.size() - sumLow + sumHigh - med * (ll)high.size();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int K, N;
    if (!(cin >> K >> N)) return 0;

    ll base = 0;  // same-side trips
    vector<pair<ll, ll> > cross;
    cross.reserve(N);
    for (int i = 0; i < N; ++i) {
        char p, q;
        ll s, t;
        cin >> p >> s >> q >> t;
        if (p == q) {
            base += (s > t ? s - t : t - s);
        } else {
            cross.push_back(make_pair(s, t));
        }
    }

    int M = (int)cross.size();
    if (M == 0) {
        cout << base << "\n";
        return 0;
    }

    sort(cross.begin(), cross.end(),
         [](const pair<ll, ll> &a, const pair<ll, ll> &b) {
             return a.first + a.second < b.first + b.second;
         });

    // One bridge.
    MedianCost all;
    for (int i = 0; i < M; ++i) {
        all.add(cross[i].first);
        all.add(cross[i].second);
    }
    ll best = all.cost();

    if (K >= 2) {
        vector<ll> pre(M + 1, 0), suf(M + 1, 0);
        MedianCost lef;
        for (int k = 1; k <= M; ++k) {
            lef.add(cross[k - 1].first);
            lef.add(cross[k - 1].second);
            pre[k] = lef.cost();
        }
        MedianCost rig;
        for (int k = 1; k <= M; ++k) {
            rig.add(cross[M - k].first);
            rig.add(cross[M - k].second);
            suf[k] = rig.cost();
        }
        for (int k = 0; k <= M; ++k) {
            ll cur = pre[k] + suf[M - k];
            if (cur < best) best = cur;
        }
    }

    cout << base + (ll)M + best << "\n";
    return 0;
}
