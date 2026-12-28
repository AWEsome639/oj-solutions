#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    const long long NEG = -1000000000000000000LL;
    while (t--) {
        int N, B;
        cin >> N >> B;
        vector<long long> U(N + 1);
        for (int i = 1; i <= N; ++i) cin >> U[i];
        long long ans = NEG;
        // Pass 1: period 1 not chosen
        {
            vector<long long> dp0(B + 1, NEG), dp1(B + 1, NEG);
            dp0[0] = 0;
            for (int i = 2; i <= N; ++i) {
                vector<long long> n0(B + 1, NEG), n1(B + 1, NEG);
                for (int j = 0; j <= B; ++j) {
                    // awake
                    if (dp0[j] != NEG || dp1[j] != NEG) {
                        n0[j] = max(dp0[j], dp1[j]);
                    }
                    // in bed
                    if (j >= 1) {
                        long long best = NEG;
                        if (dp0[j - 1] != NEG) best = max(best, dp0[j - 1]);
                        if (dp1[j - 1] != NEG) best = max(best, dp1[j - 1] + U[i]);
                        n1[j] = best;
                    }
                }
                dp0.swap(n0);
                dp1.swap(n1);
            }
            ans = max(ans, max(dp0[B], dp1[B]));
        }
        // Pass 2: period 1 chosen
        {
            vector<long long> dp0(B + 1, NEG), dp1(B + 1, NEG);
            dp1[1] = 0;
            for (int i = 2; i <= N; ++i) {
                vector<long long> n0(B + 1, NEG), n1(B + 1, NEG);
                for (int j = 0; j <= B; ++j) {
                    if (dp0[j] != NEG || dp1[j] != NEG) {
                        n0[j] = max(dp0[j], dp1[j]);
                    }
                    if (j >= 1) {
                        long long best = NEG;
                        if (dp0[j - 1] != NEG) best = max(best, dp0[j - 1]);
                        if (dp1[j - 1] != NEG) best = max(best, dp1[j - 1] + U[i]);
                        n1[j] = best;
                    }
                }
                dp0.swap(n0);
                dp1.swap(n1);
            }
            long long cand = NEG;
            if (dp0[B] != NEG) cand = max(cand, dp0[B]);
            if (dp1[B] != NEG) cand = max(cand, dp1[B] + U[1]);
            ans = max(ans, cand);
        }
        cout << ans << "\n";
    }
    return 0;
}
