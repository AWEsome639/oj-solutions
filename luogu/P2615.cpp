// P2615 NOIP2015 Magic Square
// Build an odd-order magic square following the four placement rules exactly:
// rule1 first row but not last column -> last row, right one column;
// rule2 last column but not first row -> first column, up one row;
// rule3 first row and last column -> directly below;
// rule4 otherwise -> up-right if still empty, else directly below.
// Pure ASCII source. C++14. N is odd and at most 39.
#include <cstdio>

int a[45][45];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int r = 0, c = n / 2;
    a[r][c] = 1;
    for (int k = 2; k <= n * n; ++k) {
        if (r == 0 && c != n - 1) {
            r = n - 1;
            c = c + 1;
        } else if (c == n - 1 && r != 0) {
            c = 0;
            r = r - 1;
        } else if (r == 0 && c == n - 1) {
            r = r + 1;
        } else {
            if (a[r - 1][c + 1] == 0) {
                r = r - 1;
                c = c + 1;
            } else {
                r = r + 1;
            }
        }
        a[r][c] = k;
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (j) printf(" ");
            printf("%d", a[i][j]);
        }
        printf("\n");
    }
    return 0;
}
