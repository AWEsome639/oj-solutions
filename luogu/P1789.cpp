// P1789 Minecraft survival: placing torches and glowstone
// A torch lights its own cell plus every cell within Manhattan distance 2.
// A glowstone lights every cell within Chebyshev distance 2 (a full 5x5 block).
// Count the cells of the n by n grid that stay dark afterwards.
// Pure ASCII source. C++14. n is at most 100 and the source list is tiny.
#include <cstdio>

int lit[105][105];

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    for (int t = 0; t < m; ++t) {
        int x, y;
        scanf("%d %d", &x, &y);
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                int d = (i > x ? i - x : x - i) + (j > y ? j - y : y - j);
                if (d <= 2) lit[i][j] = 1;
            }
        }
    }
    for (int t = 0; t < k; ++t) {
        int x, y;
        scanf("%d %d", &x, &y);
        for (int i = x - 2; i <= x + 2; ++i) {
            for (int j = y - 2; j <= y + 2; ++j) {
                if (i >= 1 && i <= n && j >= 1 && j <= n) lit[i][j] = 1;
            }
        }
    }
    int dark = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (!lit[i][j]) ++dark;
    printf("%d\n", dark);
    return 0;
}
