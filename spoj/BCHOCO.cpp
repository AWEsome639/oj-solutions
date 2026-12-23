#include <bits/stdc++.h>
using namespace std;

// dp[r][c][h][w] = Grundy value of sub-rectangle with top-left (r,c), size h x w
static int dp[30][30][31][31];
// timestamp trick to avoid clearing the mex table for every state
static int seen[130];
static int cur_stamp = 0;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int R, C;
        scanf("%d %d", &R, &C);

        // prefix sums of black cells (value 1)
        int pre[31][31];
        memset(pre, 0, sizeof(pre));
        for (int i = 1; i <= R; i++) {
            for (int j = 1; j <= C; j++) {
                int x;
                scanf("%d", &x);
                pre[i][j] = x + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
            }
        }

        // process rectangles by increasing height, then increasing width,
        // so every rectangle needed for a cut is already computed
        for (int h = 1; h <= R; h++) {
            for (int w = 1; w <= C; w++) {
                for (int r = 0; r + h <= R; r++) {
                    for (int c = 0; c + w <= C; c++) {
                        int blacks = pre[r + h][c + w] - pre[r][c + w]
                                   - pre[r + h][c] + pre[r][c];
                        int total = h * w;
                        int g;
                        if (blacks == 0) {
                            // all white: only move is eating it
                            g = 1;
                        } else if (blacks == total) {
                            // all black: no move possible
                            g = 0;
                        } else {
                            // mixed: try every full horizontal / vertical cut
                            cur_stamp++;
                            for (int k = 1; k < w; k++) {
                                int v = dp[r][c][h][k] ^ dp[r][c + k][h][w - k];
                                seen[v] = cur_stamp;
                            }
                            for (int k = 1; k < h; k++) {
                                int v = dp[r][c][k][w] ^ dp[r + k][c][h - k][w];
                                seen[v] = cur_stamp;
                            }
                            g = 0;
                            while (seen[g] == cur_stamp) g++;
                        }
                        dp[r][c][h][w] = g;
                    }
                }
            }
        }

        printf("%s\n", dp[0][0][R][C] ? "Venkatesh wins" : "Akhil wins");
    }
    return 0;
}
