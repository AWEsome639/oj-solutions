// Luogu P2608 / Hydro luogu-P2608  "[ZJOI2010] task arrangement"
//
// PROBLEM (this is NOT the slope-optimisation "task arrangement" family):
//   Two tasks. Task 1 repeats operation op1 exactly S1 times, task 2 repeats
//   op2 exactly S2 times. Worker i needs T1[i] seconds for one op1 and T2[i]
//   seconds for one op2. Each single operation is performed by exactly one
//   worker (it cannot be split), and a worker performs at most one operation
//   at any moment, non-preemptively. All workers are available from time 0.
//   Let E1 / E2 be the moments the two tasks are finished. Minimise E1 + E2.
//
// MODEL (pinned by the samples, esp. sample 4):
//   The S_j operations of one task form a CHAIN: operation k+1 may only start
//   after operation k has finished. Different operations of a chain may use
//   different workers, and the two chains run concurrently on distinct
//   workers. So at most two workers are busy at any instant.
//
// IDENTITY:  E1 + E2 = integral over time of (number of unfinished tasks).
//   Both unfinished -> 2 per second, one unfinished -> 1 per second. The DP
//   below accumulates exactly that quantity, so no absolute clock is stored.
//
// STATE (after i ops of task 1 and j ops of task 2 have been started):
//   g[i][j]   : minimal instant at which BOTH chains are idle.
//   f0[i][j][k] : Pareto set of pairs (t, e): task 1 is idle from t, task 2
//                 is running its next operation on worker k until e.
//   f1[i][j][k] : mirror image (task 2 idle from t, task 1 on worker k to e).
//   A pair (t1,e1) dominates (t2,e2) when t1 <= t2 and e1 <= e2.
//
// TRANSITIONS: either start one operation (on the fastest still usable
// worker), start both operations simultaneously on two distinct workers, or
// let the running operation finish. States are processed by non-decreasing
// i+j, every transition increases i+j, so the order is topological.
// Dominance pruning keeps each Pareto set tiny (S1,S2 <= 7).
//
// COMPLEXITY: O(T * S1 * S2 * N^2 * K^2), K = Pareto set size (small).
//
// ASCII only; no floating point; no clamp; all arithmetic in 64-bit.

#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll INF = (ll)4e18;

static int n, s1, s2;
static std::vector<ll> t1, t2;      // t1[i], t2[i] for worker i (0-based)
static ll mn1, mn2;                 // fastest op1 / op2 time over all workers
static std::vector<ll> mp, mq;      // mp[k] = min t1 over workers != k
static std::vector<int> ap, aq;     // argmin behind mp / mq

static ll g[12][12];
static std::vector<std::pair<ll,ll> > f0[12][12][128];
static std::vector<std::pair<ll,ll> > f1[12][12][128];
static ll ans;

// insert (x,y) into a Pareto-minimal frontier, dropping dominated pairs
static void addFront(std::vector<std::pair<ll,ll> > &v, ll x, ll y) {
    for (size_t i = 0; i < v.size(); i++)
        if (v[i].first <= x && v[i].second <= y) return;   // dominated
    size_t w = 0;
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].first >= x && v[i].second >= y) continue;  // dominates it
        v[w++] = v[i];
    }
    v.resize(w);
    v.push_back(std::make_pair(x, y));
}

// both chains idle at time t, i / j operations already started
static void relaxIdle(int i, int j, ll t) {
    if (i == s1 && j == s2) { ans = std::min(ans, 2 * t); return; }
    if (i == s1) { ans = std::min(ans, 2 * t + (ll)(s2 - j) * mn2); return; }
    if (j == s2) { ans = std::min(ans, 2 * t + (ll)(s1 - i) * mn1); return; }
    if (t < g[i][j]) g[i][j] = t;
}

static void calc(int a, int b) {
    // 1) both chains idle
    if (g[a][b] < INF && a < s1 && b < s2) {
        ll t = g[a][b];
        relaxIdle(a + 1, b, t + mn1);
        relaxIdle(a, b + 1, t + mn2);
        if (n >= 2) {
            for (int k = 0; k < n; k++) {
                ll x = t + mp[k];        // task 1 on the fastest worker != k
                ll y = t + t2[k];        // task 2 on worker k
                if (x < y) {
                    if (a + 1 == s1) ans = std::min(ans, x + y + (ll)(s2 - b - 1) * mn2);
                    else addFront(f0[a + 1][b][k], x, y);
                } else if (x == y) {
                    relaxIdle(a + 1, b + 1, y);
                } else {
                    // task 2 on k ends first; the op1 is still running on ap[k]
                    if (b + 1 == s2) ans = std::min(ans, x + y + (ll)(s1 - a - 1) * mn1);
                    else addFront(f1[a][b + 1][ap[k]], y, x);
                }
            }
        }
    }
    // 2) one chain idle, the other running on worker k
    for (int k = 0; k < n; k++) {
        // task 1 idle from t, task 2 finishing on k at e
        for (size_t z = 0; z < f0[a][b][k].size(); z++) {
            ll t = f0[a][b][k][z].first, e = f0[a][b][k][z].second;
            // (a) let the running operation finish -> both idle at e
            relaxIdle(a, b + 1, e);
            if (n < 2) continue;
            ll x = t + mp[k];        // start next op1 now on the fastest free worker
            if (x < e) {
                if (a + 1 == s1) ans = std::min(ans, x + e + (ll)(s2 - b - 1) * mn2);
                else addFront(f0[a + 1][b][k], x, e);
            } else if (x == e) {
                relaxIdle(a + 1, b + 1, e);
            } else {
                // op1 ends after e: worker k becomes free first, task 1 still runs
                for (int j = 0; j < n; j++) {
                    if (j == k) continue;
                    ll y = t + t1[j];
                    if (y <= e) continue;
                    if (b + 1 == s2) ans = std::min(ans, e + y + (ll)(s1 - a - 1) * mn1);
                    else addFront(f1[a][b + 1][j], e, y);
                }
            }
        }
        // task 2 idle from t, task 1 finishing on k at e
        for (size_t z = 0; z < f1[a][b][k].size(); z++) {
            ll t = f1[a][b][k][z].first, e = f1[a][b][k][z].second;
            relaxIdle(a + 1, b, e);
            if (n < 2) continue;
            ll x = t + mq[k];
            if (x < e) {
                if (b + 1 == s2) ans = std::min(ans, x + e + (ll)(s1 - a - 1) * mn1);
                else addFront(f1[a][b + 1][k], x, e);
            } else if (x == e) {
                relaxIdle(a + 1, b + 1, e);
            } else {
                for (int j = 0; j < n; j++) {
                    if (j == k) continue;
                    ll y = t + t2[j];
                    if (y <= e) continue;
                    if (a + 1 == s1) ans = std::min(ans, e + y + (ll)(s2 - b - 1) * mn2);
                    else addFront(f0[a + 1][b][j], e, y);
                }
            }
        }
    }
}

static void solveOne() {
    if (scanf("%d %d %d", &n, &s1, &s2) != 3) return;
    t1.assign(n, 0); t2.assign(n, 0);
    for (int i = 0; i < n; i++) {
        if (scanf("%lld %lld", &t1[i], &t2[i]) != 2) return;
    }
    mn1 = INF; mn2 = INF;
    for (int i = 0; i < n; i++) {
        if (t1[i] < mn1) mn1 = t1[i];
        if (t2[i] < mn2) mn2 = t2[i];
    }
    if (s1 == 0 && s2 == 0) { printf("0\n"); return; }
    if (s1 == 0) { printf("%lld\n", (ll)s2 * mn2); return; }
    if (s2 == 0) { printf("%lld\n", (ll)s1 * mn1); return; }

    mp.assign(n, INF); mq.assign(n, INF); ap.assign(n, -1); aq.assign(n, -1);
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            if (t1[i] < mp[k]) { mp[k] = t1[i]; ap[k] = i; }
            if (t2[i] < mq[k]) { mq[k] = t2[i]; aq[k] = i; }
        }
    }
    for (int i = 0; i <= s1; i++)
        for (int j = 0; j <= s2; j++) {
            g[i][j] = INF;
            for (int k = 0; k < n; k++) { f0[i][j][k].clear(); f1[i][j][k].clear(); }
        }
    ans = INF;
    g[0][0] = 0;
    for (int s = 0; s <= s1 + s2; s++) {
        int lo = std::max(0, s - s2), hi = std::min(s1, s);
        for (int a = lo; a <= hi; a++) calc(a, s - a);
    }
    printf("%lld\n", ans);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) solveOne();
    return 0;
}
