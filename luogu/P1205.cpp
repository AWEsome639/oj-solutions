// P1205 USACO1.2 Transformations
// Test the seven cases in numeric order and print the first one that matches:
// 1 rotate 90 clockwise, 2 rotate 180, 3 rotate 270 clockwise,
// 4 reflect horizontally, 5 reflect then rotate (any of 1..3), 6 unchanged, 7 invalid.
// Pure ASCII source. C++14. N is at most 10.
#include <cstdio>
#include <cstring>

char a[15][15];
char b[15][15];
int n;

void rot90(char src[15][15], char dst[15][15]) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) dst[i][j] = src[n - 1 - j][i];
}

void mirror(char src[15][15], char dst[15][15]) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) dst[i][j] = src[i][n - 1 - j];
}

int same(char x[15][15], char y[15][15]) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (x[i][j] != y[i][j]) return 0;
    return 1;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    char w[64];
    for (int i = 0; i < n; ++i) { scanf("%63s", w); strcpy(a[i], w); }
    for (int i = 0; i < n; ++i) { scanf("%63s", w); strcpy(b[i], w); }
    char c1[15][15], c2[15][15], c3[15][15], m[15][15];
    char m1[15][15], m2[15][15], m3[15][15];
    rot90(a, c1);
    rot90(c1, c2);
    rot90(c2, c3);
    mirror(a, m);
    rot90(m, m1);
    rot90(m1, m2);
    rot90(m2, m3);
    if (same(c1, b)) { printf("1\n"); return 0; }
    if (same(c2, b)) { printf("2\n"); return 0; }
    if (same(c3, b)) { printf("3\n"); return 0; }
    if (same(m, b)) { printf("4\n"); return 0; }
    if (same(m1, b)) { printf("5\n"); return 0; }
    if (same(m2, b)) { printf("5\n"); return 0; }
    if (same(m3, b)) { printf("5\n"); return 0; }
    if (same(a, b)) { printf("6\n"); return 0; }
    printf("7\n");
    return 0;
}
