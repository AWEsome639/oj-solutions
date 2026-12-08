// P5732 Shenji 5 practice 7: Pascal (Yang Hui) triangle
// Print the first n rows of Pascal triangle; every row starts and ends with 1
// and each inner value is the sum of the two values above it.
// Pure ASCII source. C++14. n is at most 20, so a small long long table works.
#include <cstdio>

long long c[25][25];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        c[i][0] = 1;
        c[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
        }
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= i; ++j) {
            if (j) printf(" ");
            printf("%lld", c[i][j]);
        }
        printf("\n");
    }
    return 0;
}
