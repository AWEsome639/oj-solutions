// Luogu P5725 - Two shapes: an n by n number square, then a right triangle.
// Numbers run 01,02,... with two digits per field; a blank line separates parts.
// The triangle is right aligned, each missing field becomes two spaces.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    int cur = 1;
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            printf("%02d", cur);
            ++cur;
        }
        printf("\n");
    }
    printf("\n");
    cur = 1;
    for (int r = 1; r <= n; ++r) {
        for (int c = 1; c <= n - r; ++c) printf("  ");
        for (int c = 1; c <= r; ++c) {
            printf("%02d", cur);
            ++cur;
        }
        printf("\n");
    }
    return 0;
}
