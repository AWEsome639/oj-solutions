// P5728 Closely matched opponents (flag drum equal rival)
// For every pair: each subject gap <= 5 and total score gap <= 10 counts as a pair.
// Pure ASCII source. C++14. N is at most 1000, so O(N^2) double loop is fine.
#include <cstdio>
#include <cstdlib>

int a[1005][3];
int total[1005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d %d %d", &a[i][0], &a[i][1], &a[i][2]);
        total[i] = a[i][0] + a[i][1] + a[i][2];
    }
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (abs(a[i][0] - a[j][0]) > 5) continue;
            if (abs(a[i][1] - a[j][1]) > 5) continue;
            if (abs(a[i][2] - a[j][2]) > 5) continue;
            if (abs(total[i] - total[j]) > 10) continue;
            ++ans;
        }
    }
    printf("%d\n", ans);
    return 0;
}
