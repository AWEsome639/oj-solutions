#include <bits/stdc++.h>
using namespace std;

// COLCOIN - Collecting Coins (greedy coin system)
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int n;
        cin >> n;
        vector<long long> c(n);
        for (int i = 0; i < n; ++i) {
            cin >> c[i];
        }
        sort(c.begin(), c.end());
        long long sum = 0;
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            // If last coin or sum + c[i] < next coin, can include c[i]
            if (i == n - 1 || sum + c[i] < c[i + 1]) {
                sum += c[i];
                ++ans;
            }
        }
        cout << "Case #" << case_num << ": " << ans << '\n';
    }
    return 0;
}
