#include <bits/stdc++.h>
using namespace std;

// Maximum possible total sum: 500 students * 500 strength = 250000
static const int MAXS = 250001;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (!(cin >> t)) return 0;

    // Reuse one bitset for all test cases (subset-sum reachable sums)
    static bitset<MAXS> dp;

    while (t--) {
        int n;
        if (!(cin >> n)) break;

        vector<int> a;
        a.reserve(n > 0 ? n : 0);
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            a.push_back(x);
            total += x;
        }

        // Subset-sum DP: dp[s] == true means sum s is reachable
        dp.reset();
        dp[0] = 1;
        for (size_t i = 0; i < a.size(); ++i) {
            int v = a[i];
            if (v <= 0) continue;              // ignore non-positive (defensive)
            if (v >= MAXS) continue;           // cannot shift beyond the bitset
            dp |= (dp << v);
        }

        long long half = total / 2;
        long long best = 0;
        for (long long s = half; s >= 0; --s) {
            if (dp[(size_t)s]) { best = s; break; }
        }

        long long ans = total - 2 * best;
        cout << ans << "\n";
    }

    return 0;
}
