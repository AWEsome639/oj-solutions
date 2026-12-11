#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int NEG = -1000000000;
int val[52][52];
int cur[52][52], nxt[52][52];

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j) scanf("%d", &val[i][j]);

    for (int i = 0; i <= m + 1; ++i)
        for (int j = 0; j <= m + 1; ++j) cur[i][j] = NEG;
    cur[1][1] = val[1][1];

    for (int s = 3; s <= m + n; ++s) {
        for (int i = 0; i <= m + 1; ++i)
            for (int j = 0; j <= m + 1; ++j) nxt[i][j] = NEG;
        int lox = max(1, s - n), hix = min(m, s - 1);
        for (int x1 = lox; x1 <= hix; ++x1) {
            int y1 = s - x1;
            for (int x2 = lox; x2 <= hix; ++x2) {
                int y2 = s - x2;
                int best = NEG;
                best = max(best, cur[x1][x2]);
                if (x1 > 1) best = max(best, cur[x1 - 1][x2]);
                if (x2 > 1) best = max(best, cur[x1][x2 - 1]);
                if (x1 > 1 && x2 > 1) best = max(best, cur[x1 - 1][x2 - 1]);
                if (best == NEG) continue;
                int add = val[x1][y1];
                if (x1 != x2) add += val[x2][y2];
                nxt[x1][x2] = best + add;
            }
        }
        memcpy(cur, nxt, sizeof(cur));
    }
    printf("%d\n", cur[m][m]);
    return 0;
}
