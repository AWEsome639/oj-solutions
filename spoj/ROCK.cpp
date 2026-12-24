#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int N;
        scanf("%d", &N);
        string s;
        cin >> s;
        vector<int> dp(N + 1, 0);
        for (int i = 1; i <= N; ++i) {
            dp[i] = dp[i - 1];
            int sum = 0;
            for (int j = i - 1; j >= 0; --j) {
                sum += (s[j] == '1' ? 1 : -1);
                if (sum > 0) dp[i] = max(dp[i], dp[j] + (i - j));
            }
        }
        printf("%d\n", dp[N]);
    }
    return 0;
}
