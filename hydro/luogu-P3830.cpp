#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q, n;
    if (!(cin >> q >> n)) return 0;

    cout.setf(ios::fixed);
    cout << setprecision(6);

    if (q == 1) {
        double ans = 0.0;
        for (int i = 2; i <= n; ++i) {
            ans += 2.0 / i;
        }
        cout << ans << '\n';
    } else {
        vector<vector<double>> f(n + 1, vector<double>(n + 1, 0.0));

        for (int d = 0; d <= n; ++d) {
            f[1][d] = 1.0;
        }

        for (int leaves = 2; leaves <= n; ++leaves) {
            for (int d = 1; d <= n; ++d) {
                double sum = 0.0;
                for (int left = 1; left < leaves; ++left) {
                    sum += f[left][d - 1] * f[leaves - left][d - 1];
                }
                f[leaves][d] = sum / (leaves - 1);
            }
        }

        double ans = 0.0;
        for (int d = 0; d <= n; ++d) {
            ans += 1.0 - f[n][d];
        }
        cout << ans << '\n';
    }

    return 0;
}
