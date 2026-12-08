// P1571 眼红的 Medusa：求两个名单的交集，按【第一个名单】的原始顺序输出
#include <cstdio>
#include <algorithm>
using namespace std;
static long long a[100005], b[100005];
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    for (int i = 0; i < m; ++i) scanf("%lld", &b[i]);
    sort(b, b + m);
    int cnt = 0;
    for (int i = 0; i < n; ++i)
        if (binary_search(b, b + m, a[i])) {
            if (cnt) printf(" ");
            printf("%lld", a[i]);
            ++cnt;
        }
    if (cnt) printf("\n");
    return 0;
}
