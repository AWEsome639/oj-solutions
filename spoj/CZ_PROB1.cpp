#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int NEED = 500;
    vector<int> sp2;
    int limit = 100;

    // Generate enough primes that are sums of two squares.
    while ((int)sp2.size() < NEED) {
        vector<bool> composite(limit + 1, false);

        for (int i = 2; 1LL * i * i <= limit; ++i) {
            if (!composite[i]) {
                for (long long j = 1LL * i * i; j <= limit; j += i) {
                    composite[(int)j] = true;
                }
            }
        }

        sp2.clear();
        for (int p = 2; p <= limit; ++p) {
            if (!composite[p] && (p == 2 || p % 4 == 1)) {
                sp2.push_back(p);
            }
        }

        limit *= 2;
    }

    sp2.resize(NEED);

    int maxA = sp2.back();

    // dp[a][b] = number of partitions of a using parts at most b.
    vector<vector<long long>> dp(maxA + 1, vector<long long>(4, 0));

    for (int b = 0; b <= 3; ++b) {
        dp[0][b] = 1;
    }

    for (int a = 1; a <= maxA; ++a) {
        for (int b = 1; b <= 3; ++b) {
            dp[a][b] = dp[a][b - 1];
            if (a >= b) {
                dp[a][b] += dp[a - b][b];
            }
        }
    }

    int T;
    cin >> T;

    while (T--) {
        int n, k;
        cin >> n >> k;

        int a = sp2[n - 1];
        cout << dp[a][k] << '\n';
    }

    return 0;
}
