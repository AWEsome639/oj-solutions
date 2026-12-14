#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n);
        int mx = 0;
        for (int i = 0; i < n; ++i) {
            scanf("%d", &a[i]);
            if (a[i] > mx) mx = a[i];      // largest denomination bounds the table
        }

        sort(a.begin(), a.end());           // check from small to large

        // dp[x] == 1 means x can be formed by the kept denominations
        vector<char> dp(mx + 1, 0);
        dp[0] = 1;
        int ans = 0;

        for (int i = 0; i < n; ++i) {
            int c = a[i];
            if (dp[c]) continue;            // already representable, redundant
            ++ans;                          // essential, must be kept
            // unbounded knapsack with coin c
            for (int x = c; x <= mx; ++x) {
                if (dp[x - c]) dp[x] = 1;
            }
        }

        printf("%d\n", ans);
    }
    return 0;
}
