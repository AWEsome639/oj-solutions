// LibreOJ #2133 NOI2015 "Wine Tasting" (pin jiu da hui)
// Task: for every r = 0..n-1 count pairs of suffixes with LCP >= r and
//       the maximum product a[i]*a[j] among such pairs.
//
// Algorithm:
//   1) suffix array of S (doubling + std::sort, O(n log^2 n), n <= 1e5)
//   2) Kasai LCP array: h[p] = LCP(sa[p], sa[p+1]), O(n)
//   3) process r from n-1 down to 0; union adjacent SA positions whose
//      LCP equals r.  After all edges with height >= r are merged, each
//      DSU component is exactly a group of suffixes sharing a prefix of
//      length >= r.  Pairs = sum C(size,2) (accumulated as a*b on union).
//      For the max product it is enough to keep the maximum and minimum
//      weight in each component; the best crossing product is
//      max(maxA*maxB, minA*minB).
//
// Proof of the DSU invariant: suffixes with LCP >= r form equivalence
// classes (common prefix of length r).  On the suffix array these classes
// are contiguous, and two neighbours sa[p], sa[p+1] are in the same class
// iff h[p] >= r.  Therefore unioning all adjacent edges with h >= r gives
// exactly the classes.  Processing r descending makes "h >= r" incremental.
//
// Complexity O(n log^2 n + n alpha(n)), memory O(n).

#include <bits/stdc++.h>
using namespace std;

static const long long NEG = -(1LL << 62);

static vector<int> build_sa(const string &s) {
    int n = (int)s.size();
    vector<int> sa(n), r(n), nr(n);
    for (int i = 0; i < n; ++i) {
        sa[i] = i;
        r[i] = (unsigned char)s[i];
    }
    for (int k = 1; k < n; k <<= 1) {
        auto cmp = [&](int x, int y) {
            if (r[x] != r[y]) return r[x] < r[y];
            int rx = (x + k < n) ? r[x + k] : -1;
            int ry = (y + k < n) ? r[y + k] : -1;
            return rx < ry;
        };
        sort(sa.begin(), sa.end(), cmp);
        nr[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            nr[sa[i]] = nr[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
        }
        r.swap(nr);
        if (r[sa[n - 1]] == n - 1) break;
    }
    return sa;
}

static vector<int> build_lcp(const string &s, const vector<int> &sa) {
    int n = (int)s.size();
    vector<int> rank(n);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    vector<int> h(max(0, n - 1));
    int k = 0;
    for (int i = 0; i < n; ++i) {
        int p = rank[i];
        if (p == n - 1) {
            k = 0;
            continue;
        }
        int j = sa[p + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        h[p] = k;
        if (k) --k;
    }
    return h;
}

struct DSU {
    vector<int> par, sz;
    vector<long long> mx1, mn1;
    long long pairs;
    long long best;

    explicit DSU(const vector<long long> &a) {
        int n = (int)a.size();
        par.resize(n);
        sz.assign(n, 1);
        mx1 = a;
        mn1 = a;
        pairs = 0;
        best = NEG;
        for (int i = 0; i < n; ++i) par[i] = i;
    }

    int find(int x) {
        while (par[x] != x) {
            par[x] = par[par[x]];
            x = par[x];
        }
        return x;
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;

        long long cross_max = mx1[x] * mx1[y];
        long long cross_min = mn1[x] * mn1[y];
        if (cross_max > best) best = cross_max;
        if (cross_min > best) best = cross_min;

        pairs += (long long)sz[x] * sz[y];

        if (sz[x] < sz[y]) swap(x, y);
        par[y] = x;
        sz[x] += sz[y];

        // only the extreme values of each component are needed:
        // the best crossing product is max(maxA*maxB, minA*minB).
        if (mx1[y] > mx1[x]) mx1[x] = mx1[y];
        if (mn1[y] < mn1[x]) mn1[x] = mn1[y];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    string s;
    cin >> s;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    if (n <= 1) {
        cout << "0 0\n";
        return 0;
    }

    vector<int> sa = build_sa(s);
    vector<int> h = build_lcp(s, sa);

    // bucket[p] = adjacent SA edges with LCP exactly p
    vector<vector<int>> bucket(n);
    for (int p = 0; p + 1 < n; ++p) bucket[h[p]].push_back(p);

    DSU dsu(a);
    vector<long long> ans_cnt(n, 0), ans_best(n, 0);
    for (int r = n - 1; r >= 0; --r) {
        for (int p : bucket[r]) dsu.unite(sa[p], sa[p + 1]);
        ans_cnt[r] = dsu.pairs;
        ans_best[r] = (dsu.pairs == 0 ? 0 : dsu.best);
    }

    for (int r = 0; r < n; ++r) {
        cout << ans_cnt[r] << ' ' << ans_best[r] << '\n';
    }
    return 0;
}
