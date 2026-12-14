#include <bits/stdc++.h>
using namespace std;

/* 2D prefix sums over the coordinate grid 0..5000 (1-indexed in the array).
   A target lying exactly on the border of the square is NOT destroyed, so a
   square of side m can cover at most m consecutive integer x coordinates and
   m consecutive integer y coordinates (put its borders at half integers).
   Therefore we only need the maximum sum over every window of m columns and
   m rows. */
static int s[5002][5002];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    const int N = 5000; /* coordinates are in [0, 5000] */
    for (int k = 0; k < n; ++k) {
        int x, y, v;
        scanf("%d %d %d", &x, &y, &v);
        s[x + 1][y + 1] += v; /* targets at the same place just add up */
    }

    /* build prefix sums */
    for (int i = 1; i <= N + 1; ++i) {
        for (int j = 1; j <= N + 1; ++j) {
            s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
        }
    }

    int ans = 0;
    for (int i = 0; i <= N; ++i) {
        int x1 = i + 1;
        int x2 = i + m;
        if (x2 > N + 1) x2 = N + 1; /* the square may stick out of the map */
        for (int j = 0; j <= N; ++j) {
            int y1 = j + 1;
            int y2 = j + m;
            if (y2 > N + 1) y2 = N + 1;
            int cur = s[x2][y2] - s[x1 - 1][y2] - s[x2][y1 - 1] + s[x1 - 1][y1 - 1];
            if (cur > ans) ans = cur;
        }
    }

    printf("%d\n", ans);
    return 0;
}
