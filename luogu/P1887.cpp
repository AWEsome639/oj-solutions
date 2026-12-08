// P1887 乘积最大3：由 AM-GM，M 个数尽量相等时乘积最大
// q = N/M, r = N%M ⇒ (M-r) 个 q 与 r 个 (q+1)；小的放前面 = 字典序最小
#include <cstdio>
static char buf[1 << 24];
int main() {
    long long N, M;
    if (scanf("%lld %lld", &N, &M) != 2) return 0;
    long long q = N / M, r = N % M;
    int p = 0;
    for (long long i = 0; i < M; ++i) {
        long long v = (i < M - r) ? q : q + 1;
        if (i) buf[p++] = ' ';
        char tmp[24]; int t = 0;
        if (v == 0) tmp[t++] = '0';
        while (v) { tmp[t++] = (char)('0' + v % 10); v /= 10; }
        while (t) buf[p++] = tmp[--t];
    }
    buf[p++] = '\n';
    fwrite(buf, 1, p, stdout);
    return 0;
}
