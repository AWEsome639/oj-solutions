// Luogu P2670 Minesweeper game (NOIP 2015 popular group)
// Read an n by m minefield, output the number of adjacent mines
// for every non-mine cell, keeping '*' for mine cells.
#include <cstdio>
using namespace std;
int n, m;
char g[105][105];
int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++) scanf("%s", g[i]);
    int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '*') {
                putchar('*');
            } else {
                int cnt = 0;
                for (int d = 0; d < 8; d++) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
                    if (g[ni][nj] == '*') cnt++;
                }
                putchar('0' + cnt);
            }
        }
        putchar('\n');
    }
    return 0;
}
