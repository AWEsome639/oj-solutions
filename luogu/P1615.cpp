// P1615 西游记公司：两个时刻之差（秒）× 每秒偷的台数
// 时间格式 "时:分:秒"，前导零可有可无 ⇒ 直接 scanf("%d:%d:%d")
#include <cstdio>
int main() {
    int h1, m1, s1, h2, m2, s2;
    long long n;
    if (scanf("%d:%d:%d", &h1, &m1, &s1) != 3) return 0;
    if (scanf("%d:%d:%d", &h2, &m2, &s2) != 3) return 0;
    if (scanf("%lld", &n) != 1) return 0;
    long long t1 = (long long)h1 * 3600 + m1 * 60 + s1;
    long long t2 = (long long)h2 * 3600 + m2 * 60 + s2;
    printf("%lld\n", (t2 - t1) * n);
    return 0;
}
