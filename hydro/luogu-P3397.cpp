#include <bits/stdc++.h>
using namespace std;

// 2D difference array. n,m <= 1000, so 1005*1005 ints (~4 MB) is enough.
static int a[1005][1005];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int k = 0; k < m; ++k) {
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        // Mark the rectangle [x1..x2] x [y1..y2] with four corner updates.
        ++a[x1][y1];
        --a[x1][y2 + 1];
        --a[x2 + 1][y1];
        ++a[x2 + 1][y2 + 1];
    }
    // 2D prefix sum recovers the coverage count of every cell.
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            a[i][j] += a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1];
        }
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (j > 1) putchar(' ');
            printf("%d", a[i][j]);
        }
        putchar('\n');
    }
    return 0;
}
