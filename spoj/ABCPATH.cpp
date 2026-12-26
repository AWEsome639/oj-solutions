#include <bits/stdc++.h>
using namespace std;

int main() {
    int H, W, caseNo = 1;
    while (scanf("%d %d", &H, &W) == 2 && (H != 0 || W != 0)) {
        vector<string> g(H);
        for (int i = 0; i < H; i++) {
            char buf[64];
            scanf("%s", buf);
            g[i] = buf;
        }
        vector<vector<int> > dp(H, vector<int>(W, 0));
        for (int i = 0; i < H; i++)
            for (int j = 0; j < W; j++)
                if (g[i][j] == 'A') dp[i][j] = 1;
        int ans = 0;
        int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
        for (int ci = 0; ci < 26; ci++) {
            char ch = char('A' + ci);
            for (int i = 0; i < H; i++) {
                for (int j = 0; j < W; j++) {
                    if (g[i][j] != ch || dp[i][j] == 0) continue;
                    if (dp[i][j] > ans) ans = dp[i][j];
                    if (ci == 25) continue;
                    for (int d = 0; d < 8; d++) {
                        int ni = i + dr[d], nj = j + dc[d];
                        if (ni < 0 || ni >= H || nj < 0 || nj >= W) continue;
                        if (g[ni][nj] == char(ch + 1)) {
                            if (dp[i][j] + 1 > dp[ni][nj]) dp[ni][nj] = dp[i][j] + 1;
                        }
                    }
                }
            }
        }
        printf("Case %d: %d\n", caseNo++, ans);
    }
    return 0;
}
