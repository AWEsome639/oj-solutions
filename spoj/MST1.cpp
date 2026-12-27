#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> nums(T);
    int mx = 1;
    for (int i = 0; i < T; ++i) { scanf("%d", &nums[i]); if (nums[i] > mx) mx = nums[i]; }
    vector<unsigned char> dp(mx + 1, 0);
    for (int i = 2; i <= mx; ++i) {
        int best = (int)dp[i - 1] + 1;
        if (i % 2 == 0) { int v = (int)dp[i / 2] + 1; if (v < best) best = v; }
        if (i % 3 == 0) { int v = (int)dp[i / 3] + 1; if (v < best) best = v; }
        dp[i] = (unsigned char)best;
    }
    for (int i = 0; i < T; ++i) printf("Case %d: %d\n", i + 1, (int)dp[nums[i]]);
    return 0;
}
