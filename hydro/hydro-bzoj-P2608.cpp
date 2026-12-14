// Hydro luogu-P2608 / Luogu P2608  "[ZJOI2010] task arrangement"
//
// ---------------------------------------------------------------- problem --
// T test cases.  Pairs of operations: op1 must be repeated S1 times (task 1),
// op2 must be repeated S2 times (task 2).  Worker i needs T1[i] seconds for
// one op1 and T2[i] seconds for one op2.  One operation is executed by one
// worker, non-preemptively; a worker runs at most one operation at a time.
// Everything starts at time 0.  E1 / E2 = completion times of the two tasks.
// Minimise E1 + E2.
//
// --------------------------------------------------------------- the model --
// The S1 op1s of task 1 are executed ONE AFTER ANOTHER (they form a chain);
// likewise for task 2.  The two chains may run concurrently on different
// workers, and consecutive operations of the same chain may use different
// workers (a hand-off).  This is pinned by the samples:
//   * sample 4 would be 36 instead of 41 if one chain's operations could run
//     in parallel,   and 41 is what the official hint describes: worker 3 does
//     operations 1..3 of task 1 while worker 2 does all of task 2, then worker
//     2 does the last op1.
// A brute force over "all interleavings x all worker assignments" on the four
// official samples reproduces exactly 100 / 162 / 84 / 41, so this is the
// intended model (the sample outputs are the true optima, not approximations).
//
// ---------------------------------------------------------------- identity --
// E1 + E2 = integral over time of (number of unfinished tasks).  We therefore
// never need an absolute clock inside the state: we only compare completion
// times, so plain "earliest start" scheduling is fine.
//
// -------------------------------------------------- structural reduction 1 --
// When a chain wants to start its next operation, at most ONE machine can be
// busy, namely the one running the other chain's current operation (each chain
// is serial).  Hence, if a chain uses only its two fastest machines, at least
// one of them is free.  Replacing any non-candidate machine by that free
// candidate never increases a completion time, so
//      there is an optimal schedule in which task 1 only uses the two workers
//      with the smallest T1 and task 2 only uses the two workers with the
//      smallest T2.
// That is at most 4 distinct workers, independent of N.
//
// -------------------------------------------------- structural reduction 2 --
// Waiting can be optimal (it may pay to wait for the fastest machine instead
// of using the second fastest).  We model this by "start at max(ready, free)":
// if the chosen worker is busy the operation simply starts when it frees up.
// Delaying beyond that never helps, because machine availability only grows
// and the objective is monotonically increasing in every start time.  So the
// search below, over (interleaving, worker choice), is exhaustive.
//
// --------------------------------------------------------------------- dp --
// Layer by layer over k = i + j (operations already started).  For each cell
// (i,j) keep a PARETO FRONTIER of states
//      state = (r1, r2, f[0..K-1])
//   r1 / r2 : earliest moment the next op of task 1 / task 2 may start
//             (0 initially, then the completion time of the last operation)
//   f[w]    : moment worker w becomes free (0 = never used)
// A state A dominates B when A <= B component-wise: any continuation of B can
// be replayed from A with no larger completion times.  Equal states must be
// de-duplicated by index order, otherwise two equal states "dominate" each
// other and both get dropped (that bug cost us one debugging round).
//
// Complexity: O(T * S1 * S2 * F * K * F2) with F the frontier size and K <= 4;
// S1,S2 <= 7 so F stays in the thousands even for N = 100.
//
// Values: every completion time is a sum of at most 14 terms of value 1e6, so
// everything fits comfortably in 64 bits (no 32-bit overflow, no __int128
// needed -- as expected for this title; note this is NOT the slope-optimisation
// "task arrangement" series P2365/P5785/P5786, which is a different problem).
//
// ASCII only, C++14, scanf, no fread, no recursion, no floating point.

#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstring>

typedef long long ll;

static const int MAXK = 4;      /* at most 4 candidate workers             */
static const ll  INF64 = (ll)4e18;

static int N, S1, S2;
static ll  T1[128], T2[128];

struct State {
    ll r1, r2;                  /* chain ready times                       */
    ll f[MAXK];                 /* worker free times (candidate slots)     */
};

/* a <= b component-wise */
static bool leq(const State &a, const State &b) {
    if (a.r1 > b.r1 || a.r2 > b.r2) return false;
    for (int i = 0; i < MAXK; ++i)
        if (a.f[i] > b.f[i]) return false;
    return true;
}

static std::vector<State> dp[9][9];

int main(void) {
    int TC;
    if (scanf("%d", &TC) != 1) return 1;
    while (TC--) {
        if (scanf("%d %d %d", &N, &S1, &S2) != 3) return 1;
        for (int i = 0; i < N; ++i)
            if (scanf("%lld %lld", &T1[i], &T2[i]) != 2) return 1;

        /* ---- candidate workers: 2 fastest for T1 union 2 fastest for T2 -- */
        std::vector<int> ord1(N), ord2(N);
        for (int i = 0; i < N; ++i) { ord1[i] = i; ord2[i] = i; }
        std::sort(ord1.begin(), ord1.end(), [](int x, int y) { return T1[x] < T1[y]; });
        std::sort(ord2.begin(), ord2.end(), [](int x, int y) { return T2[x] < T2[y]; });

        int cand[MAXK], K = 0;
        for (int i = 0; i < 2 && i < N; ++i) cand[K++] = ord1[i];
        for (int i = 0; i < 2 && i < N; ++i) {
            bool have = false;
            for (int j = 0; j < K; ++j) if (cand[j] == ord2[i]) have = true;
            if (!have) cand[K++] = ord2[i];
        }
        int slot[128];
        for (int i = 0; i < 128; ++i) slot[i] = -1;
        for (int i = 0; i < K; ++i) slot[cand[i]] = i;

        /* ---- per-task machine lists: the 2 fastest inside the candidate set */
        std::vector<int> ca(K), cb(K);
        for (int i = 0; i < K; ++i) { ca[i] = i; cb[i] = i; }
        std::sort(ca.begin(), ca.end(), [&](int x, int y) { return T1[cand[x]] < T1[cand[y]]; });
        std::sort(cb.begin(), cb.end(), [&](int x, int y) { return T2[cand[x]] < T2[cand[y]]; });
        int use1[2], use2[2], n1 = 0, n2 = 0;
        for (int i = 0; i < K && i < 2; ++i) use1[n1++] = ca[i];
        for (int i = 0; i < K && i < 2; ++i) use2[n2++] = cb[i];

        for (int i = 0; i <= S1; ++i)
            for (int j = 0; j <= S2; ++j) dp[i][j].clear();

        State init;
        init.r1 = init.r2 = 0;
        for (int i = 0; i < MAXK; ++i) init.f[i] = 0;
        dp[0][0].push_back(init);

        for (int sum = 0; sum <= S1 + S2; ++sum) {
            int ilo = sum - S2; if (ilo < 0) ilo = 0;
            int ihi = sum;      if (ihi > S1) ihi = S1;
            for (int i = ilo; i <= ihi; ++i) {
                int j = sum - i;
                std::vector<State> &cur = dp[i][j];
                if (cur.empty()) continue;

                /* ---- Pareto frontier, order-preserving insertion -------- */
                std::vector<State> keep;
                keep.reserve(cur.size());
                for (size_t x = 0; x < cur.size(); ++x) {
                    bool dominated = false;
                    for (size_t y = 0; y < keep.size(); ++y)
                        if (leq(keep[y], cur[x])) { dominated = true; break; }
                    if (dominated) continue;                 /* equal or worse */
                    size_t w = 0;
                    for (size_t y = 0; y < keep.size(); ++y)
                        if (!leq(cur[x], keep[y])) keep[w++] = keep[y];
                    keep.resize(w);
                    keep.push_back(cur[x]);
                }
                cur.swap(keep);

                /* ---- expand ---- */
                for (size_t z = 0; z < cur.size(); ++z) {
                    const State s = cur[z];
                    if (i < S1) {
                        for (int q = 0; q < n1; ++q) {
                            int w = use1[q];
                            ll st = s.r1 > s.f[w] ? s.r1 : s.f[w];
                            ll nv = st + T1[cand[w]];
                            State t = s;
                            t.r1 = nv;
                            t.f[w] = nv;
                            dp[i + 1][j].push_back(t);
                        }
                    }
                    if (j < S2) {
                        for (int q = 0; q < n2; ++q) {
                            int w = use2[q];
                            ll st = s.r2 > s.f[w] ? s.r2 : s.f[w];
                            ll nv = st + T2[cand[w]];
                            State t = s;
                            t.r2 = nv;
                            t.f[w] = nv;
                            dp[i][j + 1].push_back(t);
                        }
                    }
                }
            }
        }

        ll ans = INF64;
        for (size_t z = 0; z < dp[S1][S2].size(); ++z) {
            ll v = dp[S1][S2][z].r1 + dp[S1][S2][z].r2;
            if (v < ans) ans = v;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
