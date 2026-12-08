// P1716 双调序列：排序后交替取「最大值、最小值、次大、次小…」
#include <cstdio>
#include <algorithm>
using namespace std;
static long long a[1005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    sort(a, a + n);
    int L = 0, R = n - 1;
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) printf("%lld\n", a[R--]);
        else            printf("%lld\n", a[L++]);
    }
    return 0;
}
