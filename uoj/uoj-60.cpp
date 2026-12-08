#include <cstdio>
typedef long long ll;
static const ll MOD = 998244353LL;
static char obuf[1 << 22];
static int olen = 0;
static void wstr(const char *s) { while (*s) obuf[olen++] = *s++; }
static void wint(int v) {
    char tmp[12]; int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) { tmp[t++] = char('0' + v % 10); v /= 10; }
    while (t > 0) obuf[olen++] = tmp[--t];
}
static void flushIfBig() { if (olen > (1 << 22) - 64) { fwrite(obuf, 1, olen, stdout); olen = 0; } }
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    // 答案 = 4 * 3^(n-1) mod MOD
    ll e = n - 1, base = 3, r = 1;
    while (e > 0) { if (e & 1) r = r * base % MOD; base = base * base % MOD; e >>= 1; }
    ll ans = 4 * r % MOD;
    wint((int)ans); obuf[olen++] = '\n';
    for (int i = 0; i < n; ++i) {
        wstr("A 0 0 0 0\n");
        flushIfBig();
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
