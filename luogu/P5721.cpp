// Luogu P5721 - Numeric right triangle.
// Numbers 01,02,03,... are placed row by row with two digits per field.
// Row i contains (n - i + 1) numbers, so the triangle shrinks downwards.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    int cur = 1;
    for (int row = 1; row <= n; ++row) {
        for (int col = 0; col < n - row + 1; ++col) {
            printf("%02d", cur);
            ++cur;
        }
        printf("\n");
    }
    return 0;
}
