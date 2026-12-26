#include <bits/stdc++.h>
using namespace std;

// dp[i][c]: minimal cost to type first i chars, with CapsLock state c (0: off, 1: on)
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long X, Y, Z;
    string S;
    cin >> X >> Y >> Z >> S;
    int N = S.size();

    const long long INF = 1LL << 60;
    vector<vector<long long>> dp(N + 1, vector<long long>(2, INF));
    dp[0][0] = 0; // start with CapsLock off

    for (int i = 0; i < N; ++i) {
        for (int c = 0; c <= 1; ++c) {
            // Type current character with current CapsLock state
            char want = S[i];
            // What will be printed if we press only 'a' key?
            char print_a = (c == 0 ? 'a' : 'A');
            // What will be printed if we press 'a'+Shift?
            char print_A = (c == 0 ? 'A' : 'a');

            // Option 1: Press only 'a' key
            if (want == print_a) {
                dp[i + 1][c] = min(dp[i + 1][c], dp[i][c] + X);
            }
            // Option 2: Press 'a'+Shift
            if (want == print_A) {
                dp[i + 1][c] = min(dp[i + 1][c], dp[i][c] + Y);
            }
            // Option 3: Toggle CapsLock, then type
            int nc = c ^ 1;
            // After toggle, what will be printed if we press only 'a' key?
            char print_a2 = (nc == 0 ? 'a' : 'A');
            char print_A2 = (nc == 0 ? 'A' : 'a');
            // Press only 'a' key after toggle
            if (want == print_a2) {
                dp[i + 1][nc] = min(dp[i + 1][nc], dp[i][c] + Z + X);
            }
            // Press 'a'+Shift after toggle
            if (want == print_A2) {
                dp[i + 1][nc] = min(dp[i + 1][nc], dp[i][c] + Z + Y);
            }
        }
    }
    cout << min(dp[N][0], dp[N][1]) << '\n';
    return 0;
}
