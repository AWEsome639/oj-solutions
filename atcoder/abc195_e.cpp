#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 1;
    vector<char> S(N + 1), X(N + 1);
    scanf("%s", &S[1]);
    scanf("%s", &X[1]);
    // dp[r] : 当前后缀处理完、进入第 i 轮时余数为 r 是否对高桥有利
    vector<char> dp(7, 0), nd(7, 0);
    dp[0] = 1; // 空串余数 0 -> 终局 0 是 7 的倍数
    for (int i = N; i >= 1; i--) {
        int d = S[i] - '0';
        for (int r = 0; r < 7; r++) {
            int r0 = (r * 10) % 7;
            int r1 = (r * 10 + d) % 7;
            if (X[i] == 'T') nd[r] = (dp[r0] || dp[r1]) ? 1 : 0;
            else nd[r] = (dp[r0] && dp[r1]) ? 1 : 0;
        }
        dp = nd;
    }
    printf("%s\n", dp[0] ? "Takahashi" : "Aoki");
    return 0;
}
