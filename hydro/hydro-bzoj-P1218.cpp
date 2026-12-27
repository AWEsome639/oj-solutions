#include <bits/stdc++.h>
using namespace std;

// ASCII comment: 2D prefix sum solution

const int MAXN = 5002; // 0..5000, so need up to 5001

int sum[MAXN][MAXN];

int main() {
    int n, R;
    scanf("%d%d", &n, &R);
    for (int i = 0; i < n; ++i) {
        int x, y, v;
        scanf("%d%d%d", &x, &y, &v);
        // Shift by 1 to avoid 0-index prefix sum issues
        ++x; ++y;
        sum[x][y] += v;
    }
    // Build 2D prefix sum
    for (int i = 1; i < MAXN; ++i) {
        for (int j = 1; j < MAXN; ++j) {
            sum[i][j] += sum[i-1][j] + sum[i][j-1] - sum[i-1][j-1];
        }
    }
    int ans = 0;
    // Try all possible top-left corners (x1, y1)
    // The square is (x1, y1) to (x2, y2), exclusive of x2 and y2
    // But since on the edge is not included, we need to consider (x1+1, y1+1) to (x2-1, y2-1)
    // But since we shifted by 1, just use (x1, y1) to (x2-1, y2-1)
    if (R > 5001) R = 5001;
    for (int x1 = 1; x1 + R - 1 <= 5001; ++x1) {
        int x2 = x1 + R - 1;
        for (int y1 = 1; y1 + R - 1 <= 5001; ++y1) {
            int y2 = y1 + R - 1;
            int val = sum[x2][y2] - sum[x1-1][y2] - sum[x2][y1-1] + sum[x1-1][y1-1];
            if (val > ans) ans = val;
        }
    }
    printf("%d\n", ans);
    return 0;
}
