#include <bits/stdc++.h>
using namespace std;
const int OFF = 13000;
const int SZ = 26001;
typedef bitset<SZ> BS;
int main() {
    int H, W;
    if (scanf("%d %d", &H, &W) != 2) return 0;
    vector<vector<int>> A(H, vector<int>(W)), B(H, vector<int>(W));
    for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) scanf("%d", &A[i][j]);
    for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) scanf("%d", &B[i][j]);
    vector<vector<BS>> dp(H, vector<BS>(W));
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            int d = abs(A[i][j] - B[i][j]);
            if (i == 0 && j == 0) {
                dp[0][0].set(OFF + d);
                dp[0][0].set(OFF - d);
                continue;
            }
            BS cur;
            if (i > 0) {
                cur |= (dp[i-1][j] << d);
                cur |= (dp[i-1][j] >> d);
            }
            if (j > 0) {
                cur |= (dp[i][j-1] << d);
                cur |= (dp[i][j-1] >> d);
            }
            dp[i][j] = cur;
        }
    }
    const BS& f = dp[H-1][W-1];
    int best = INT_MAX;
    for (int v = -SZ/2; v <= SZ/2; v++) {
        int idx = v + OFF;
        if (idx < 0 || idx >= SZ) continue;
        if (f.test(idx)) { int x = abs(v); if (x < best) best = x; }
    }
    printf("%d\n", best);
    return 0;
}
