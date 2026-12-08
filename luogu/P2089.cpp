#include <cstdio>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int a[10];
    int total = 0;
    // >= 10 and <= 30 otherwise impossible; count first by a quick pass
    if (n < 10 || n > 30) {
        printf("0\n");
        return 0;
    }
    int cnt = 0;
    for (a[0] = 1; a[0] <= 3; ++a[0])
    for (a[1] = 1; a[1] <= 3; ++a[1])
    for (a[2] = 1; a[2] <= 3; ++a[2])
    for (a[3] = 1; a[3] <= 3; ++a[3])
    for (a[4] = 1; a[4] <= 3; ++a[4])
    for (a[5] = 1; a[5] <= 3; ++a[5])
    for (a[6] = 1; a[6] <= 3; ++a[6])
    for (a[7] = 1; a[7] <= 3; ++a[7])
    for (a[8] = 1; a[8] <= 3; ++a[8])
    for (a[9] = 1; a[9] <= 3; ++a[9]) {
        int s = a[0] + a[1] + a[2] + a[3] + a[4] + a[5] + a[6] + a[7] + a[8] + a[9];
        if (s == n) ++cnt;
    }
    if (cnt == 0) {
        printf("0\n");
        return 0;
    }
    printf("%d\n", cnt);
    for (a[0] = 1; a[0] <= 3; ++a[0])
    for (a[1] = 1; a[1] <= 3; ++a[1])
    for (a[2] = 1; a[2] <= 3; ++a[2])
    for (a[3] = 1; a[3] <= 3; ++a[3])
    for (a[4] = 1; a[4] <= 3; ++a[4])
    for (a[5] = 1; a[5] <= 3; ++a[5])
    for (a[6] = 1; a[6] <= 3; ++a[6])
    for (a[7] = 1; a[7] <= 3; ++a[7])
    for (a[8] = 1; a[8] <= 3; ++a[8])
    for (a[9] = 1; a[9] <= 3; ++a[9]) {
        int s = a[0] + a[1] + a[2] + a[3] + a[4] + a[5] + a[6] + a[7] + a[8] + a[9];
        if (s != n) continue;
        for (int i = 0; i < 10; ++i) printf("%d ", a[i]);
        printf("\n");
    }
    return 0;
}
