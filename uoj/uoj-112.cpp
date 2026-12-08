// UOJ #112 【APIO2015】Palembang Bridges
// K <= 2 bridges, N residents on two banks of a 1-wide river.
//
// Model.
//   same side (P==Q): cost |S-T|, independent of bridges.
//   cross side      : cost 1 + min_j ( |S-x_j| + |T-x_j| ), x_j = bridge position.
// Sum over all residents.  K=1 -> median of the 2M endpoints (S_i,T_i of cross
// residents).  K=2 -> sort cross residents by S_i+T_i; an optimum exists where a
// prefix uses the left bridge and the suffix the right one, so try every split
// and take prefix/suffix median costs (running median with two heaps).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <climits>
#include <cassert>
#include <algorithm>
#include <vector>
#include <string>
#include <queue>
#include <numeric>
#include <utility>
#include <functional>

typedef long long ll;

// Maintains a multiset and the value sum |v - median| after each insertion.
struct MedianCost {
    // L: max-heap (lower half, holds the median when size is odd), R: min-heap.
    std::priority_queue<ll> L;
    std::priority_queue<ll, std::vector<ll>, std::greater<ll> > R;
    ll sumL = 0, sumR = 0;

    void rebalance() {
        while (L.size() > R.size() + 1) {
            ll t = L.top(); L.pop(); sumL -= t;
            R.push(t); sumR += t;
        }
        while (L.size() < R.size()) {
            ll t = R.top(); R.pop(); sumR -= t;
            L.push(t); sumL += t;
        }
    }
    void add(ll v) {
        if (L.empty() || v <= L.top()) { L.push(v); sumL += v; }
        else                           { R.push(v); sumR += v; }
        rebalance();
    }
    ll cost() const {                      // requires non-empty
        ll m = L.top();
        return m * (ll)L.size() - sumL + sumR - m * (ll)R.size();
    }
    bool empty() const { return L.empty() && R.empty(); }
};

static ll solveOne(const std::vector<ll>& v) {   // K = 1 over 2M endpoints
    MedianCost mc;
    for (size_t i = 0; i < v.size(); i++) mc.add(v[i]);
    return mc.empty() ? 0 : mc.cost();
}

int main() {
    int K, N;
    if (scanf("%d %d", &K, &N) != 2) return 0;
    assert(N >= 1);
    if (K > 2) K = 2;                 // "at most K bridges"; more than 2 never needed
    if (K < 1) K = 1;

    std::vector<ll> sameCost;         // fixed part (same-side residents)
    std::vector<std::pair<ll, ll> > cross;  // (S, T) of cross-river residents
    sameCost.reserve(N);
    cross.reserve(N);

    char p[4], q[4];
    ll s, t;
    for (int i = 0; i < N; i++) {
        if (scanf("%1s %lld %1s %lld", p, &s, q, &t) != 4) return 0;
        assert(s >= 0 && s <= 1000000000LL);
        assert(t >= 0 && t <= 1000000000LL);
        assert(p[0] == 'A' || p[0] == 'B');
        assert(q[0] == 'A' || q[0] == 'B');
        if (p[0] == q[0]) sameCost.push_back((ll)llabs(s - t));
        else              cross.push_back(std::make_pair(s, t));
    }

    ll fixed = 0;
    for (size_t i = 0; i < sameCost.size(); i++) fixed += sameCost[i];

    const int M = (int)cross.size();
    ll best = 0;                       // K = 1 answer over the cross residents
    if (M > 0) {
        std::vector<ll> pts;
        pts.reserve(2 * (size_t)M);
        for (int i = 0; i < M; i++) { pts.push_back(cross[i].first); pts.push_back(cross[i].second); }
        best = solveOne(pts);
    }

    if (K >= 2 && M >= 2) {
        // Sort by the interval midpoint S+T; ties arbitrary (identical midpoints
        // give identical per-group cost, so any order is optimal for that pair).
        std::sort(cross.begin(), cross.end(),
                  [](const std::pair<ll, ll>& a, const std::pair<ll, ll>& b) {
                      return a.first + a.second < b.first + b.second;
                  });
        std::vector<ll> pre(M + 1, 0), suf(M + 1, 0);
        {
            MedianCost mc;
            for (int i = 0; i < M; i++) {
                mc.add(cross[i].first); mc.add(cross[i].second);
                pre[i + 1] = mc.cost();
            }
        }
        {
            MedianCost mc;
            for (int i = M - 1; i >= 0; i--) {
                mc.add(cross[i].first); mc.add(cross[i].second);
                suf[i] = mc.cost();
            }
        }
        for (int i = 0; i <= M; i++) best = std::min(best, pre[i] + suf[i]);
    }

    ll ans = fixed + (ll)M + best;     // +1 river crossing per cross resident
    assert(ans >= 0);
    printf("%lld\n", ans);
    return 0;
}
