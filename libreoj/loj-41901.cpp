#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long i64;
static const i64 BIG = 1000000000000000LL;

int a[105][105];
i64 tag[105][105];
int n, m;
i64 total;

static i64 try_size(int R, int C) {
    if (total % (1LL * R * C)) return BIG;
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= m; ++j) tag[i][j] = 0;
    i64 swings = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (i > 0) tag[i][j] += tag[i - 1][j];
            if (j > 0) tag[i][j] += tag[i][j - 1];
            if (i > 0 && j > 0) tag[i][j] -= tag[i - 1][j - 1];
            i64 dec = tag[i][j];
            i64 cur = a[i][j] - dec;
            if (cur < 0) return BIG;
            if (cur > 0) {
                if (i + R > n || j + C > m) return BIG;
                swings += cur;
                tag[i][j] += cur;
                tag[i + R][j] -= cur;
                tag[i][j + C] -= cur;
                tag[i + R][j + C] += cur;
            }
        }
    }
    return swings;
}

int main() {
    scanf("%d%d", &n, &m);
    total = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            scanf("%d", &a[i][j]);
            total += a[i][j];
        }
    i64 ans = total;
    for (int R = 1; R <= n; ++R)
        for (int C = 1; C <= m; ++C) {
            if (1LL * R * C > total) break;
            i64 v = try_size(R, C);
            if (v < ans) ans = v;
        }
    printf("%lld\n", ans);
    return 0;
}
