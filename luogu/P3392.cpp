#include <cstdio>

char g[55][55];
int white[55], blue[55], red[55];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%s", g[i]) != 1) return 0;
        for (int j = 0; j < m; ++j) {
            if (g[i][j] == 'W') ++white[i];
            else if (g[i][j] == 'B') ++blue[i];
            else ++red[i];
        }
    }
    int best = 1 << 30;
    // rows [0,i) white, [i,j) blue, [j,n) red ; each band at least one row
    for (int i = 1; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int cost = 0;
            for (int r = 0; r < i; ++r) cost += m - white[r];
            for (int r = i; r < j; ++r) cost += m - blue[r];
            for (int r = j; r < n; ++r) cost += m - red[r];
            if (cost < best) best = cost;
        }
    }
    printf("%d\n", best);
    return 0;
}
