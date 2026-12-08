// P5731 Shenji 5 practice 6: snakelike square matrix
// Fill an n by n matrix clockwise in a spiral starting from the top left corner
// with the value 1. Every cell is printed with width 3, padded by a leading space.
// Pure ASCII source. C++14. n is at most 9.
#include <cstdio>

int a[15][15];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int v = 1;
    int top = 0, bot = n - 1, lf = 0, rt = n - 1;
    while (top <= bot && lf <= rt) {
        for (int j = lf; j <= rt; ++j) a[top][j] = v++;
        ++top;
        for (int i = top; i <= bot; ++i) a[i][rt] = v++;
        --rt;
        if (top <= bot) {
            for (int j = rt; j >= lf; --j) a[bot][j] = v++;
            --bot;
        }
        if (lf <= rt) {
            for (int i = bot; i >= top; --i) a[i][lf] = v++;
            ++lf;
        }
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) printf("%3d", a[i][j]);
        printf("\n");
    }
    return 0;
}
