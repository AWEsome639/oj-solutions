// Luogu P2209 [USACO13OPEN] Fuel Economy S
//
// Greedy ("buy fuel at the cheapest station you can still reach"):
//   At station i, let j be the FIRST station to the right with price[j] < price[i].
//   * If j is within one tank (x[j] - x[i] <= G): every station between i and j
//     costs at least price[i], so buy just enough to arrive at j with 0 fuel.
//   * Otherwise every station reachable from i costs at least price[i], so fill
//     the tank to G here.
//   The destination D is modelled as a station with price 0; buying there is never
//   needed, and it makes the "next strictly cheaper station" always exist.
//
// next-cheaper is computed for all stations with a monotonic stack: O(N).
// Total complexity: O(N log N) (sorting) + O(N), memory O(N).
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

struct Station {
    long long x;   // position on the road
    long long p;   // price per unit of fuel
};

static bool byPosition(const Station &a, const Station &b) {
    return a.x < b.x;
}

int main() {
    long long n, G, B, D;
    if (scanf("%lld %lld %lld %lld", &n, &G, &B, &D) != 4) return 0;

    vector<Station> s;
    s.reserve((size_t)n + 1);
    for (long long i = 0; i < n; ++i) {
        long long x, p;
        if (scanf("%lld %lld", &x, &p) != 2) return 0;
        // A station at D (or past it) can never be used: the trip ends at D.
        if (x >= D) continue;
        s.push_back(Station{x, p});
    }
    sort(s.begin(), s.end(), byPosition);

    // Stations sharing one position: only the cheapest one can matter.
    vector<Station> a;
    a.reserve(s.size() + 1);
    for (size_t i = 0; i < s.size(); ++i) {
        if (!a.empty() && a.back().x == s[i].x) {
            if (s[i].p < a.back().p) a.back().p = s[i].p;
        } else {
            a.push_back(s[i]);
        }
    }
    a.push_back(Station{D, 0});  // virtual destination: price 0, never buy
    int m = (int)a.size();

    // nxt[i] = first j > i with a[j].p < a[i].p (always exists for i < m-1,
    // because the destination has price 0).
    vector<int> nxt(m), stk;
    stk.reserve(m);
    for (int i = m - 1; i >= 0; --i) {
        while (!stk.empty() && a[stk.back()].p >= a[i].p) stk.pop_back();
        nxt[i] = stk.empty() ? m - 1 : stk.back();
        stk.push_back(i);
    }

    long long fuel = B, cost = 0, at = 0;
    for (int i = 0; i < m; ++i) {
        long long d = a[i].x - at;
        if (d > G || d > fuel) {  // cannot even get here
            puts("-1");
            return 0;
        }
        fuel -= d;
        at = a[i].x;
        if (i == m - 1) break;  // destination reached
        long long gap = a[nxt[i]].x - a[i].x;
        long long need = min(G, gap);  // min(G, gap) also covers "next cheaper is too far"
        if (fuel < need) {
            cost += (need - fuel) * a[i].p;
            fuel = need;
        }
    }

    printf("%lld\n", cost);
    return 0;
}
