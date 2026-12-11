#include <bits/stdc++.h>
using namespace std;

/*
 * bzoj 1706 [usaco2007 Nov] relays (cow relay race)
 *   n <= 1e6 (number of runways in the relay), t <= 100 runways,
 *   vertex ids <= 1000, length_i <= 1000.
 *   Need the minimum total length of a walk from s to e that uses EXACTLY n
 *   runways (edge repetitions allowed: the statement only forbids two distinct
 *   runways joining the same pair of vertices, not re-using a runway).
 *
 * Solution: min-plus (tropical) matrix power.
 *   A[i][j] = min length of one runway between i and j, INF if none.
 *   Then (A^k)[i][j] = min total length of a walk i->j with exactly k runways,
 *   because min-plus product concatenates walks (A^a x A^b = A^(a+b)).
 *   Answer = (A^n)[s][e], computed by binary exponentiation while keeping only
 *   the s-row of the accumulating product, so the cost is
 *   O(V^3 log n) for the squarings plus O(V^2 log n) for the row updates.
 *   V = number of distinct vertices <= 2t = 200.
 *
 * Overflow: a walk of n <= 1e6 runways has length <= 1e6 * 1e3 = 1e9, but a
 * min-plus product may add two such values, so all arithmetic is done in
 * 64-bit; INF = 4e18 and any entry reaching it is skipped (a + INF would stay
 * finite but >= INF, so it never improves a cell, and 4e18 + 1e9 < 9.2e18 does
 * not overflow either).
 *
 * Apple clang note: no std::__gcd / no platform specific extensions used.
 */

typedef long long ll;
static const ll INF = (ll)4e18;

static int V;

/* C = A (min,+) B, all matrices are V*V row-major. */
static void minplusMul(const vector<ll> &A, const vector<ll> &B, vector<ll> &C) {
    C.assign((size_t)V * V, INF);
    for (int i = 0; i < V; i++) {
        const ll *arow = &A[(size_t)i * V];
        ll *crow = &C[(size_t)i * V];
        for (int k = 0; k < V; k++) {
            ll a = arow[k];
            if (a >= INF) continue;
            const ll *brow = &B[(size_t)k * V];
            for (int j = 0; j < V; j++) {
                ll t = a + brow[j];
                if (t < crow[j]) crow[j] = t;
            }
        }
    }
}

/* row = row (min,+) B, row is 1*V (walk lengths already accumulated). */
static void minplusRow(const vector<ll> &row, const vector<ll> &B, vector<ll> &out) {
    out.assign((size_t)V, INF);
    for (int k = 0; k < V; k++) {
        ll a = row[k];
        if (a >= INF) continue;
        const ll *brow = &B[(size_t)k * V];
        for (int j = 0; j < V; j++) {
            ll t = a + brow[j];
            if (t < out[j]) out[j] = t;
        }
    }
}

int main() {
    ll n;
    int t, s, e;
    if (scanf("%lld %d %d %d", &n, &t, &s, &e) != 4) return 0;

    vector<int> eu(t), ev(t), ew(t);
    unordered_map<int, int> id;
    id.reserve(4 * t + 8);
    for (int i = 0; i < t; i++) {
        int len, u, v;
        if (scanf("%d %d %d", &len, &u, &v) != 3) return 0;
        eu[i] = u;
        ev[i] = v;
        ew[i] = len;
        if (!id.count(u)) { int k = (int)id.size(); id[u] = k; }
        if (!id.count(v)) { int k = (int)id.size(); id[v] = k; }
    }
    V = (int)id.size();

    if (!id.count(s) || !id.count(e) || n <= 0) {
        /* The statement guarantees a walk exists; keep the program total. */
        printf("-1\n");
        return 0;
    }
    int S = id[s], E = id[e];

    /* A = adjacency of single runways */
    vector<ll> A((size_t)V * V, INF);
    for (int i = 0; i < t; i++) {
        int u = id[eu[i]], v = id[ev[i]];
        ll w = ew[i];
        if (w < A[(size_t)u * V + v]) A[(size_t)u * V + v] = w;
        if (w < A[(size_t)v * V + u]) A[(size_t)v * V + u] = w;
    }

    /* row vector: exactly 0 runways, sitting on S */
    vector<ll> row((size_t)V, INF);
    row[S] = 0;

    vector<ll> P = A, tmp, nrow;
    ll k = n;
    while (k > 0) {
        if (k & 1LL) {
            minplusRow(row, P, nrow);
            row.swap(nrow);
        }
        k >>= 1;
        if (k > 0) {
            minplusMul(P, P, tmp);
            P.swap(tmp);
        }
    }

    printf("%lld\n", row[E]);
    return 0;
}
