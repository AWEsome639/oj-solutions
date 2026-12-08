// Luogu P4924 Scarlet's array magic
// Fill an n by n matrix with 1..n*n row major, then apply m spells.
// Each spell rotates the (2r+1) square centered at (x,y) by 90 degrees,
// z=0 clockwise and z=1 counter clockwise. Simulate with a temp copy.
#include <cstdio>
using namespace std;
int n, m;
int a[505][505], b[505][505];
int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int val = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) a[i][j] = val++;
    while (m--) {
        int x, y, r, z;
        if (scanf("%d %d %d %d", &x, &y, &r, &z) != 4) return 0;
        for (int i = x - r; i <= x + r; i++)
            for (int j = y - r; j <= y + r; j++) b[i][j] = a[i][j];
        for (int i = x - r; i <= x + r; i++) {
            for (int j = y - r; j <= y + r; j++) {
                int dx = i - x, dy = j - y;
                int ni, nj;
                if (z == 0) {
                    ni = x + dy;
                    nj = y - dx;
                } else {
                    ni = x - dy;
                    nj = y + dx;
                }
                a[ni][nj] = b[i][j];
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j > 1) putchar(' ');
            printf("%d", a[i][j]);
        }
        putchar('\n');
    }
    return 0;
}
