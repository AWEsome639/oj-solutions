#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, s;
    if (!(cin >> n >> s)) return 0;
    vector<ll> l(n), r(n), mn(n);
    for (int i = 1; i <= n - 1; ++i) {
        cin >> l[i] >> r[i];
        mn[i] = min(l[i], r[i]);
    }
    // suf[i] = sum_{j=i}^{n-1} min(l[j], r[j]), suf[n] = 0
    vector<ll> suf(n + 1, 0);
    for (int i = n - 1; i >= 1; --i) suf[i] = suf[i + 1] + mn[i];

    const ll INF = (1LL << 62);
    ll best = INF;
    int bestDir = 0; // 1 = initial run of L, 2 = initial run of R
    int bestK = 0;   // length of the initial run

    // Initial run of k left moves: feasible iff k <= s - 1.
    ll cur = 0;
    for (int k = 1; k <= min(s - 1, n - 1); ++k) {
        cur += l[k];
        ll cost;
        if (k == n - 1) cost = cur;
        else cost = cur + r[k + 1] + (k + 2 <= n - 1 ? suf[k + 2] : 0);
        if (cost < best) { best = cost; bestDir = 1; bestK = k; }
    }
    // Initial run of k right moves: feasible iff k <= n - s.
    cur = 0;
    for (int k = 1; k <= min(n - s, n - 1); ++k) {
        cur += r[k];
        ll cost;
        if (k == n - 1) cost = cur;
        else cost = cur + l[k + 1] + (k + 2 <= n - 1 ? suf[k + 2] : 0);
        if (cost < best) { best = cost; bestDir = 2; bestK = k; }
    }

    // Recover direction sequence.
    vector<char> dir(n, 0); // dir[i] for edge/step i (1..n-1): 'L' or 'R'
    int k = bestK;
    for (int i = 1; i <= k; ++i) dir[i] = (bestDir == 1 ? 'L' : 'R');
    if (k < n - 1) {
        dir[k + 1] = (bestDir == 1 ? 'R' : 'L');
        for (int i = k + 2; i <= n - 1; ++i)
            dir[i] = (l[i] <= r[i] ? 'L' : 'R');
    }

    // Construct a permutation of 1..n starting at s realizing dir[].
    vector<int> p(n + 1, 0);
    p[1] = s;
    vector<int> vals;
    vals.reserve(n);
    if (bestDir == 1) {
        // p[2..k+1] = k, k-1, ..., 1 (all < s)
        for (int j = 1; j <= k; ++j) p[j + 1] = k - j + 1;
        for (int x = k + 1; x <= n; ++x) if (x != s) vals.push_back(x);
    } else {
        // p[2..k+1] = n-k+1, ..., n (all > s >= 1)
        for (int j = 1; j <= k; ++j) p[j + 1] = n - k + j;
        for (int x = 1; x <= n - k; ++x) if (x != s) vals.push_back(x);
    }
    // Suffix positions k+2..n: split into maximal blocks of L-edges,
    // reverse the sorted values within each block.
    int pos = k + 2;
    int idx = 0;
    int m = (int)vals.size();
    while (pos <= n) {
        int a = pos;
        while (pos < n && dir[pos] == 'L') ++pos;
        int b = pos;
        int len = b - a + 1;
        for (int j = 0; j < len; ++j) p[b - j] = vals[idx + j];
        idx += len;
        pos = b + 1;
    }

    // Sanity (O(n)): all values used once, signs match, cost matches best.
    // (disabled in release; verified in local tests)
    cout << best << "\n";
    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << p[i];
    }
    cout << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
// Fix (r55): original assumed exactly s-1 left jumps and sorted diffs,
// and emitted only interval-expansion orders. Real feasibility depends
// only on the initial monotone run (k L's requires k<=s-1, k R's requires
// k<=n-s); later steps are free. DP over initial run + block-reversal
// construction realizes the chosen direction pattern.
