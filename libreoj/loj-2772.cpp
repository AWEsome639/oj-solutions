#include <bits/stdc++.h>
using namespace std;

// LOJ 2772 / ROI 2017 Day2 "Antimatter"
//
// Let f[i] = maximum guaranteed EXTRA profit (beyond the value V*i of the
// i grams already in the container) when starting with i grams, where
// V = 1e9.  Stopping gives extra profit 0.
// Choosing experiment j (allowed if i + r_j <= a):
//   - pay c_j,
//   - nature adds t in [l_j, r_j],
//   - new state is i+t with value V*(i+t) + f[i+t].
// Hence:
//   f[i] = max(0, max_j ( min_{t in [l_j,r_j]} (V*(i+t)+f[i+t]) - c_j )).
// Define w[x] = V*x + f[x].  Then
//   f[i] = max(0, max_j ( min_{x in [i+l_j, i+r_j]} w[x] - V*i - c_j )).
//
// Process i from a downwards.  When outer index reaches k, f[k] is final, so
// w[k] is known.  A monotone stack + DSU maintains prefix-of-suffix range
// minima of the already inserted values w[k..a]: for any R >= k,
// min(w[k..R]) can be obtained in near O(1) from the DSU component of R.
// Then for every experiment j with i = k-l_j >= 0 and i+r_j <= a, query
// R = i+r_j = k-l_j+r_j and relax f[i].

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a;
    if (!(cin >> n >> a)) return 0;
    vector<int> L(n), R(n), C(n);
    for (int j = 0; j < n; ++j) cin >> L[j] >> R[j] >> C[j];

    const long long V = 1000000000LL;
    vector<long long> f(a + 1, 0);
    vector<long long> w(a + 1, 0);
    vector<long long> mn(a + 1, 0);
    vector<int> parent(a + 1), sz(a + 1, 1), stk;
    stk.reserve(a + 1);
    for (int x = 0; x <= a; ++x) parent[x] = x;

    auto findRoot = [&](int x) {
        int r = x;
        while (parent[r] != r) r = parent[r];
        while (parent[x] != x) {
            int y = parent[x];
            parent[x] = r;
            x = y;
        }
        return r;
    };

    for (int k = a; k >= 0; --k) {
        w[k] = f[k] + V * k;
        mn[k] = w[k];
        // Merge k with following components whose minimum w is >= w[k].
        while (!stk.empty() && w[k] <= w[stk.back()]) {
            int y = stk.back();
            stk.pop_back();
            int rx = findRoot(k);
            int ry = findRoot(y);
            if (rx != ry) {
                if (sz[rx] > sz[ry]) swap(rx, ry);
                parent[rx] = ry;
                sz[ry] += sz[rx];
                if (mn[rx] < mn[ry]) mn[ry] = mn[rx];
            }
        }
        stk.push_back(k);

        for (int j = 0; j < n; ++j) {
            int i = k - L[j];
            if (i < 0) continue;
            if (i + R[j] > a) continue;
            int root = findRoot(i + R[j]);
            long long cand = mn[root] - V * i - C[j];
            if (cand > f[i]) f[i] = cand;
        }
    }

    cout << f[0] << '\n';
    return 0;
}
