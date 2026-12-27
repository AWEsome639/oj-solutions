#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 1000000007;

// Fast add
inline void add(int &a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
    if (a < 0) a += MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<int> A(N), B(N);
        for (int i = 0; i < N; ++i) {
            cin >> A[i] >> B[i];
        }

        // dp[s]: number of ways to distribute s crackers among first i foxlings
        vector<int> dp(M + 1, 0), ndp(M + 1, 0);
        dp[0] = 1;

        for (int i = 0; i < N; ++i) {
            // Prefix sum for sliding window
            vector<int> pref(M + 2, 0); // pref[s] = sum_{t=0}^{s} dp[t]
            for (int s = 0; s <= M; ++s) {
                pref[s + 1] = pref[s];
                add(pref[s + 1], dp[s]);
            }
            for (int s = 0; s <= M; ++s) {
                int l = s - B[i];
                int r = s - A[i];
                if (r < 0) {
                    ndp[s] = 0;
                    continue;
                }
                l = max(l, 0);
                // ndp[s] = pref[r+1] - pref[l]
                int val = pref[r + 1] - pref[l];
                if (val < 0) val += MOD;
                ndp[s] = val;
            }
            dp.swap(ndp);
            fill(ndp.begin(), ndp.end(), 0);
        }
        cout << dp[M] << '\n';
    }
    return 0;
}
