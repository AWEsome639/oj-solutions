// P1851 好朋友：找第一个 a ≥ s 使得 a 与 b=ds(a) 互为「非常好友」(ds(ds(a))==a 且 ds(a)!=a)
// ds(n) = n 的真因子之和（不含自身）
#include <cstdio>
static long long ds(long long n) {
    if (n <= 1) return 0;
    long long s = 1;
    for (long long d = 2; d * d <= n; ++d)
        if (n % d == 0) { s += d; if (d * d != n) s += n / d; }
    return s;
}
int main() {
    long long s;
    if (scanf("%lld", &s) != 1) return 0;
    for (long long a = s; a <= 2000000LL; ++a) {
        long long b = ds(a);
        if (b != a && b > 1 && ds(b) == a) { printf("%lld %lld\n", a, b); return 0; }
    }
    return 0;
}
