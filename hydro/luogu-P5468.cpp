#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static const ll INF = (ll)4e18;
static const int MAXT = 1000;

// Line: y = k * x + b
struct Line {
    ll k, b;
    inline ll eval(ll x) const { return k * x + b; }
};

// Lower hull of lines with strictly decreasing slopes,
// queried at non-decreasing x through an amortized O(1) pointer.
struct Hull {
    vector<Line> v;
    int ptr;

    Hull() : ptr(0) {}

    // slopes: l.k > m.k > r.k ; the middle line is useless when
    // cross(l, m) >= cross(m, r)
    static inline bool bad(const Line &l, const Line &m, const Line &r) {
        lll a = (lll)(m.b - l.b) * (m.k - r.k);
        lll d = (lll)(r.b - m.b) * (l.k - m.k);
        return a >= d;
    }

    void add(ll k, ll b) {
        Line cur;
        cur.k = k;
        cur.b = b;
        while (!v.empty() && v.back().k == k) {
            if (v.back().b <= b) return;  // old line is never worse
            v.pop_back();
        }
        while (v.size() >= 2 && bad(v[v.size() - 2], v.back(), cur)) v.pop_back();
        v.push_back(cur);
        if (ptr >= (int)v.size()) ptr = (int)v.size() - 1;
    }

    ll query(ll x) {
        while (ptr + 1 < (int)v.size() && v[ptr + 1].eval(x) <= v[ptr].eval(x)) ++ptr;
        return v[ptr].eval(x);
    }
};

int main() {
    int n, m;
    ll A, B, C;
    if (scanf("%d %d %lld %lld %lld", &n, &m, &A, &B, &C) != 5) return 0;

    vector<int> X(m), Y(m);
    vector<ll> P(m), Q(m);
    vector<vector<int> > byP(MAXT + 1), byQ(MAXT + 1);

    for (int i = 0; i < m; ++i) {
        scanf("%d %d %lld %lld", &X[i], &Y[i], &P[i], &Q[i]);
        byP[(int)P[i]].push_back(i);
        byQ[(int)Q[i]].push_back(i);
    }

    vector<Hull> hull(n + 1);
    vector<ll> dp(m, INF);
    ll ans = INF;

    for (int t = 0; t <= MAXT; ++t) {
        // trains arriving at time t become available for departures at time >= t
        for (size_t id = 0; id < byQ[t].size(); ++id) {
            int j = byQ[t][id];
            if (dp[j] >= INF) continue;
            ll q = Q[j];
            ll k = -2 * A * q;
            ll b = dp[j] + A * q * q - B * q;
            hull[Y[j]].add(k, b);
        }
        // trains departing at time t
        for (size_t id = 0; id < byP[t].size(); ++id) {
            int i = byP[t][id];
            ll p = P[i];
            ll base = A * p * p + B * p + C;
            if (X[i] == 1) {
                if (base < dp[i]) dp[i] = base;
            }
            if (!hull[X[i]].v.empty()) {
                ll val = hull[X[i]].query(p) + base;
                if (val < dp[i]) dp[i] = val;
            }
            if (Y[i] == n && dp[i] < INF) {
                ll total = dp[i] + Q[i];
                if (total < ans) ans = total;
            }
        }
    }

    printf("%lld\n", ans);
    return 0;
}
