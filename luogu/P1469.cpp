// P1469 找筷子：全部数异或，成对抵消，剩下就是落单的
// n ≤ 1e7+1、空间 8MB ⇒ 必须用大块 fread 快读，且不存数组
#include <cstdio>
#include <cstdlib>
static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline long long readLL() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
int main() {
    long long n = readLL();
    long long x = 0;
    for (long long i = 0; i < n; ++i) x ^= readLL();
    printf("%lld\n", x);
    return 0;
}
