#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int l, n;
    cin >> l >> n;

    vector<long long> dp(l + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < n; ++i) {
        int m, s;
        cin >> m >> s;

        if (m == 0) {
            for (int j = 0; j <= l; ++j) {
                dp[j] *= (long long)(s + 1);
            }
            continue;
        }

        vector<long long> ndp(l + 1, 0);

        for (int r = 0; r < m; ++r) {
            long long sum = 0;
            deque<pair<int, long long>> dq; // (index, value)

            for (int j = r; j <= l; j += m) {
                // add current dp[j] to window
                sum += dp[j];
                // remove elements outside window of size s+1
                if (!dq.empty() && dq.front().first < j - s * m) {
                    sum -= dq.front().second;
                    dq.pop_front();
                }

                ndp[j] = sum;

                // push current dp[j] into deque
                dq.push_back({j, dp[j]});
            }
        }

        dp.swap(ndp);
    }

    cout << dp[l] << "\n";
    return 0;
}
