#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int N, L, D;
        cin >> N >> L >> D;
        string W;
        cin >> W;

        long long dp[3] = {0, 1, 0}; // dp[carry+1], carry in {-1,0,1}
        int carry = 0;

        for (int i = 0; i < N; ++i) {
            int w_i;
            if (i < L) {
                w_i = W[L - 1 - i] - '0';
            } else {
                w_i = 0;
            }

            long long ndp[3] = {0, 0, 0};
            for (int c = -1; c <= 1; ++c) {
                long long cur = dp[c + 1];
                if (cur == 0) continue;
                for (int s = -1; s <= 1; ++s) {
                    int val = s + c - w_i;
                    if (val % 2 != 0) continue;
                    int nc = val / 2;
                    if (nc < -1 || nc > 1) continue;
                    ndp[nc + 1] = (ndp[nc + 1] + cur) % D;
                }
            }
            for (int j = 0; j < 3; ++j) dp[j] = ndp[j];
        }

        cout << dp[1] % D << '\n';
    }

    return 0;
}
