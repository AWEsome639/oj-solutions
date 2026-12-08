// LOJ 2596 「NOIP2011」铺地毯
// 编号从大到小找第一张覆盖 (x,y) 的地毯: a <= x <= a+g 且 b <= y <= b+k
#include <bits/stdc++.h>
using namespace std;

struct Carpet { long long a, b, g, k; };

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Carpet> c(n);
    for (int i = 0; i < n; ++i) {
        long long a, b, g, k;
        if (scanf("%lld %lld %lld %lld", &a, &b, &g, &k) != 4) return 0;
        c[i] = {a, b, g, k};
    }
    long long x, y;
    if (scanf("%lld %lld", &x, &y) != 2) return 0;
    for (int i = n - 1; i >= 0; --i) {
        if (x >= c[i].a && x <= c[i].a + c[i].g &&
            y >= c[i].b && y <= c[i].b + c[i].k) {
            printf("%d\n", i + 1);
            return 0;
        }
    }
    printf("-1\n");
    return 0;
}
