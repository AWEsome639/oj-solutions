#include <cstdio>
#include <cstring>

static void toggle(int t[15][15], int r, int c, int m, int n) {
    t[r][c] ^= 1;
    if (r > 0) t[r - 1][c] ^= 1;
    if (r + 1 < m) t[r + 1][c] ^= 1;
    if (c > 0) t[r][c - 1] ^= 1;
    if (c + 1 < n) t[r][c + 1] ^= 1;
}

int main() {
    int m, n;
    scanf("%d %d", &m, &n);
    int g[15][15];
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &g[i][j]);

    int best[15][15];
    memset(best, 0, sizeof(best));
    int bestCnt = -1;

    for (int mask = 0; mask < (1 << n); mask++) {
        int fl[15][15];
        memset(fl, 0, sizeof(fl));
        int t[15][15];
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                t[i][j] = g[i][j];

        for (int j = 0; j < n; j++)
            if ((mask >> j) & 1) {
                fl[0][j] = 1;
                toggle(t, 0, j, m, n);
            }

        for (int i = 1; i < m; i++)
            for (int j = 0; j < n; j++)
                if (t[i - 1][j] == 1) {
                    fl[i][j] = 1;
                    toggle(t, i, j, m, n);
                }

        bool ok = true;
        for (int j = 0; j < n; j++)
            if (t[m - 1][j] == 1) { ok = false; break; }
        if (!ok) continue;

        int cnt = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                cnt += fl[i][j];

        if (bestCnt == -1 || cnt < bestCnt) {
            bestCnt = cnt;
            memcpy(best, fl, sizeof(fl));
        } else if (cnt == bestCnt) {
            bool smaller = false;
            bool decided = false;
            for (int i = 0; i < m && !decided; i++) {
                for (int j = 0; j < n; j++) {
                    if (fl[i][j] == best[i][j]) continue;
                    if (fl[i][j] < best[i][j]) smaller = true;
                    decided = true;
                    break;
                }
            }
            if (smaller) memcpy(best, fl, sizeof(fl));
        }
    }

    if (bestCnt == -1) {
        printf("IMPOSSIBLE\n");
        return 0;
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d", best[i][j]);
            if (j + 1 < n) printf(" ");
        }
        printf("\n");
    }
    return 0;
}
