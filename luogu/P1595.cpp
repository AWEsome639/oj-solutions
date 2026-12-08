// P1595 信封问题：错排数 !n
// !1 = 0, !2 = 1, !n = (n-1) * (!(n-1) + !(n-2))
#include <cstdio>
typedef long long ll;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static ll d[25];
    d[1] = 0; d[2] = 1;
    for (int i = 3; i <= n; ++i) d[i] = (ll)(i - 1) * (d[i-1] + d[i-2]);
    printf("%lld\n", d[n]);
    return 0;
}
