#include <bits/stdc++.h>
using namespace std;

// MAXSUMSU - Maximum subset sum (max subarray sum)
// For each test case, output the maximum sum of a contiguous subarray (non-empty)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        long long best = LLONG_MIN;
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            if (i == 0) {
                cur = x;
                best = x;
            } else {
                cur = max((long long)x, cur + x);
                best = max(best, cur);
            }
        }
        cout << best << '\n';
    }
    return 0;
}
