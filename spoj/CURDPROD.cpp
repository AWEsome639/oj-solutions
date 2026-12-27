#include <bits/stdc++.h>
using namespace std;

// CURDPROD - CURD PRODUCERS

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long T;
        cin >> n >> T;
        vector<long long> q(n);
        long long min_q = LLONG_MAX;
        for (int i = 0; i < n; ++i) {
            cin >> q[i];
            if (q[i] < min_q) min_q = q[i];
        }

        long long lo = 0, hi = min_q * T, ans = hi;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            // Compute total units produced by time mid
            long long total = 0;
            for (int i = 0; i < n; ++i) {
                total += mid / q[i];
                if (total >= T) break; // early break
            }
            if (total >= T) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
