#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        string S;
        cin >> S;
        vector<long long> X(N);
        for (int i = 0; i < N; i++) cin >> X[i];
        vector<long long> Y(N - 1);
        for (int i = 0; i < N - 1; i++) cin >> Y[i];

        // dp[i][0] = max happiness for prefix up to day i (0-indexed) with day i being R
        // dp[i][1] = max happiness for prefix up to day i (0-indexed) with day i being S
        // We use rolling variables.
        long long dpR, dpS;
        // Day 0
        if (S[0] == 'R') {
            dpR = 0;
            dpS = -X[0];
        } else {
            dpR = -X[0];
            dpS = 0;
        }

        for (int i = 1; i < N; i++) {
            long long newR, newS;
            // If day i is R:
            //   from day i-1 R: no bonus
            //   from day i-1 S: no bonus (bonus only for R->S)
            // cost: if S[i]=='R', cost 0; else cost X[i]
            long long costR = (S[i] == 'R') ? 0 : -X[i];
            newR = max(dpR, dpS) + costR;

            // If day i is S:
            //   from day i-1 R: bonus Y[i-1]
            //   from day i-1 S: no bonus
            // cost: if S[i]=='S', cost 0; else cost X[i]
            long long costS = (S[i] == 'S') ? 0 : -X[i];
            newS = max(dpR + Y[i - 1], dpS) + costS;

            dpR = newR;
            dpS = newS;
        }

        cout << max(dpR, dpS) << "\n";
    }
    return 0;
}
