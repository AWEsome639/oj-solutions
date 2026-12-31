#include <bits/stdc++.h>
using namespace std;
const long long INF = (long long)4e18;
long long C;
long long solve(vector<vector<long long>> a) {
    int h = a.size(), w = a[0].size();
    vector<vector<long long>> dp(h, vector<long long>(w, INF));
    long long best = INF;
    for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) {
        long long inc = dp[i][j];
        if (inc < INF && inc + a[i][j] < best) best = inc + a[i][j];
        long long base = min(inc, a[i][j]);
        if (i + 1 < h) dp[i + 1][j] = min(dp[i + 1][j], base + C);
        if (j + 1 < w) dp[i][j + 1] = min(dp[i][j + 1], base + C);
    }
    return best;
}
int main() {
    int H, W;
    scanf("%d %d %lld", &H, &W, &C);
    vector<vector<long long>> A(H, vector<long long>(W));
    for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) scanf("%lld", &A[i][j]);
    long long ans = INF;
    for (int r = 0; r < 4; r++) {
        ans = min(ans, solve(A));
        vector<vector<long long>> B(W, vector<long long>(H));
        for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) B[W - 1 - j][i] = A[i][j];
        A = B; int t = H; H = W; W = t;
    }
    printf("%lld\n", ans);
    return 0;
}
