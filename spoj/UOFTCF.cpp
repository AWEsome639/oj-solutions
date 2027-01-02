/* UOFTCF - A Pleasant Stroll
   Two walkers go down row by row; each may shift left/right by one.
   Score 1 per row where they stand side by side (cols differ by 1).
*/
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int S;
    if (scanf("%d", &S) != 1) return 0;
    while (S--) {
        int R, C;
        scanf("%d %d", &R, &C);
        vector<vector<char> > g(R, vector<char>(C, '.'));
        char buf[4096];
        for (int i = 0; i < R; i++) {
            scanf("%s", buf);
            for (int j = 0; j < C && buf[j]; j++) g[i][j] = buf[j];
        }
        const int NEG = -1000000;
        vector<vector<int> > prev(C, vector<int>(C, NEG)), cur(C, vector<int>(C, NEG));
        for (int a = 0; a < C; a++) {
            if (g[0][a] != '.') continue;
            for (int b = a + 1; b < C; b++) {
                if (g[0][b] != '.') continue;
                int sc = (b == a + 1) ? 1 : 0;
                prev[a][b] = max(prev[a][b], sc);
            }
        }
        for (int i = 1; i < R; i++) {
            for (int a = 0; a < C; a++) for (int b = 0; b < C; b++) cur[a][b] = NEG;
            for (int a = 0; a < C; a++) {
                if (g[i - 1][a] != '.') continue;
                for (int b = a + 1; b < C; b++) {
                    if (prev[a][b] == NEG) continue;
                    for (int da = -1; da <= 1; da++) {
                        int na = a + da;
                        if (na < 0 || na >= C || g[i][na] != '.') continue;
                        for (int db = -1; db <= 1; db++) {
                            int nb = b + db;
                            if (nb < 0 || nb >= C || g[i][nb] != '.') continue;
                            if (na == nb) continue;
                            int x = na, y = nb;
                            if (x > y) { int t = x; x = y; y = t; }
                            int sc = prev[a][b] + ((y == x + 1) ? 1 : 0);
                            if (x < y && sc > cur[x][y]) cur[x][y] = sc;
                        }
                    }
                }
            }
            prev.swap(cur);
        }
        int ans = NEG;
        for (int a = 0; a < C; a++) for (int b = a + 1; b < C; b++) if (prev[a][b] > ans) ans = prev[a][b];
        if (ans == NEG) printf("Detour\n"); else printf("%d\n", ans);
    }
    return 0;
}
