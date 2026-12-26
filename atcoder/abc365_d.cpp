#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    auto winMove = [](char a) -> char {
        if (a == 'R') return 'P';
        if (a == 'P') return 'S';
        return 'R';
    };
    const int NEG = -1000000000;
    vector<array<int, 2>> dp(N);
    dp[0][0] = 1;  // win
    dp[0][1] = 0;  // draw
    for (int i = 1; i < N; ++i) {
        char wCur = winMove(S[i]), dCur = S[i];
        char wPrev = winMove(S[i - 1]), dPrev = S[i - 1];
        dp[i][0] = dp[i][1] = NEG;
        if (wPrev != wCur) dp[i][0] = max(dp[i][0], dp[i - 1][0] + 1);
        if (dPrev != wCur) dp[i][0] = max(dp[i][0], dp[i - 1][1] + 1);
        if (wPrev != dCur) dp[i][1] = max(dp[i][1], dp[i - 1][0]);
        if (dPrev != dCur) dp[i][1] = max(dp[i][1], dp[i - 1][1]);
    }
    cout << max(dp[N - 1][0], dp[N - 1][1]) << '\n';
    return 0;
}
