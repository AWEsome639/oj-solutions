#include <bits/stdc++.h>
using namespace std;

// Precompute all cubes <= 100000
vector<int> cubes;
const int MAXN = 100000;
int dp[MAXN + 1];

void precompute() {
    for (int i = 1; ; ++i) {
        int c = i * i * i;
        if (c > MAXN) break;
        cubes.push_back(c);
    }
    // DP: dp[n] = min number of cubes to sum to n
    dp[0] = 0;
    for (int n = 1; n <= MAXN; ++n) {
        dp[n] = INT_MAX;
        for (int c : cubes) {
            if (c > n) break;
            if (dp[n - c] + 1 < dp[n]) {
                dp[n] = dp[n - c] + 1;
            }
        }
    }
}

int main() {
    // ASCII only comments
    precompute();
    int n, case_num = 1;
    while (scanf("%d", &n) != EOF) {
        printf("Case #%d: %d\n", case_num++, dp[n]);
    }
    return 0;
}
