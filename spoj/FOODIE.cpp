#include <bits/stdc++.h>
using namespace std;

// 0/1 knapsack over rack totals
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> rack_totals(n);
        for (int i = 0; i < n; ++i) {
            int r;
            cin >> r;
            int sum = 0;
            for (int j = 0; j < r; ++j) {
                int x;
                cin >> x;
                sum += x;
            }
            rack_totals[i] = sum;
        }
        vector<int> dp(k + 1, 0);
        for (int i = 0; i < n; ++i) {
            int wt = rack_totals[i];
            for (int j = k; j >= wt; --j) {
                dp[j] = max(dp[j], dp[j - wt] + wt);
            }
        }
        cout << dp[k] << '\n';
    }
    return 0;
}
