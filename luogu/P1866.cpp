// P1866 编号：M_i 升序排序后，第 i 个（0-indexed）可选 M[i]−i 个
// （前面 i 个已占掉 i 个 ≤ M[i] 的数），累乘取模；某一步 ≤0 ⇒ 无解输出 0
#include <cstdio>
#include <algorithm>
using namespace std;
static int m[55];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &m[i]);
    sort(m, m + n);
    long long ans = 1;
    for (int i = 0; i < n; ++i) {
        long long c = (long long)m[i] - i;
        if (c <= 0) { ans = 0; break; }
        ans = ans * c % 1000000007LL;
    }
    printf("%lld\n", ans);
    return 0;
}
