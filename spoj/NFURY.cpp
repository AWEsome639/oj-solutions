#include <bits/stdc++.h>
using namespace std;

// Precompute the minimum number of squares for all A in [1, 1000]
const int MAX_A = 1000;
int dp[MAX_A + 1];

int main() {
    // ASCII comment: Precompute dp[i] = min number of squares to sum to i
    dp[0] = 0;
    for (int i = 1; i <= MAX_A; ++i) {
        dp[i] = i; // worst case: all 1^2
        for (int j = 1; j * j <= i; ++j) {
            dp[i] = min(dp[i], 1 + dp[i - j * j]);
        }
    }

    int T;
    scanf("%d", &T);
    while (T--) {
        int A;
        scanf("%d", &A);
        printf("%d\n", dp[A]);
    }
    return 0;
}
