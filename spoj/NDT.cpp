#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static ull A, B, M;
static ull mulmod(ull x, ull y) { return (ull)((__uint128_t)x * y % M); }
static ull pw(ull b, ull e) {
    ull r = 1 % M; b %= M;
    while (e) { if (e & 1) r = mulmod(r, b); b = mulmod(b, b); e >>= 1; }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    char *buf = (char *)malloc(1 << 22);
    int pos = 0;
    while (T--) {
        scanf("%llu %llu %llu", &A, &B, &M);
        ull v = pw(A, B);               // A^B mod M
        v = (v + M - 1) % M + 1;        // map 0 -> M, range 1..M
        char tmp[24]; int L = 0;
        if (!v) tmp[L++] = '0';
        while (v) { tmp[L++] = (char)('0' + v % 10); v /= 10; }
        while (L) buf[pos++] = tmp[--L];
        buf[pos++] = '\n';
    }
    fwrite(buf, 1, pos, stdout);
    return 0;
}
