#include <cstdio>
#include <cmath>
static long double Cb[40][40];
int main() {
    for (int i = 0; i < 40; i++) { Cb[i][0] = 1; Cb[i][i] = 1; for (int j = 1; j < i; j++) Cb[i][j] = Cb[i - 1][j - 1] + Cb[i - 1][j]; }
    int T; if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        int G, N; scanf("%d %d", &G, &N);
        static int need[40];
        int total = 0;
        for (int i = 0; i < N; i++) { scanf("%d", &need[i]); total += need[i]; }
        static long double cur[40], nxt[40];
        for (int s = 0; s <= G; s++) cur[s] = 0;
        cur[0] = 1;
        for (int i = 0; i < N; i++) {
            for (int s = 0; s <= G; s++) nxt[s] = 0;
            for (int s = 0; s <= G; s++) {
                if (cur[s] == 0) continue;
                for (int c = need[i]; s + c <= G; c++) nxt[s + c] += cur[s] * Cb[s + c][c];
            }
            for (int s = 0; s <= G; s++) cur[s] = nxt[s];
        }
        long double denom = 1;
        for (int i = 0; i < G; i++) denom *= (long double)N;
        long double prob = (total > G) ? 0 : cur[G] / denom * 100;
        printf("Case #%d: %.6Lf\n", tc, prob);
    }
    return 0;
}
