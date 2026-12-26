#include <bits/stdc++.h>
using namespace std;

// dp[i][j]: min cost to reach T[0..j) after processing first i bags
// dp[0][0] = 0, others = INF

int main() {
    string T;
    cin >> T;
    int N;
    cin >> N;
    vector<vector<string>> bags(N);
    for (int i = 0; i < N; ++i) {
        int A;
        cin >> A;
        bags[i].resize(A);
        for (int j = 0; j < A; ++j) {
            cin >> bags[i][j];
        }
    }
    const int INF = 1e9;
    int L = T.size();
    vector<vector<int>> dp(N + 1, vector<int>(L + 1, INF));
    dp[0][0] = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= L; ++j) {
            if (dp[i][j] == INF) continue;
            // Option 1: do nothing
            dp[i + 1][j] = min(dp[i + 1][j], dp[i][j]);
            // Option 2: pick a string from bag i
            for (const string& s : bags[i]) {
                int len = s.size();
                if (j + len <= L && T.substr(j, len) == s) {
                    dp[i + 1][j + len] = min(dp[i + 1][j + len], dp[i][j] + 1);
                }
            }
        }
    }
    int ans = dp[N][L];
    if (ans == INF) cout << -1 << endl;
    else cout << ans << endl;
    return 0;
}
