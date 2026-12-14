#include <bits/stdc++.h>
using namespace std;

// Buffered output: fast enough for 3e6 lines.
static char obuf[1 << 20];
static size_t opos = 0;

inline void flushOut() {
    if (opos > 0) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
}

inline void writeInt(long long x) {
    if (opos + 24 > sizeof(obuf)) flushOut();
    char tmp[24];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    while (x > 0) {
        tmp[len++] = char('0' + (int)(x % 10));
        x /= 10;
    }
    while (len > 0) obuf[opos++] = tmp[--len];
    obuf[opos++] = '\n';
}

int main() {
    int n = 0;
    long long p = 0;
    if (scanf("%d %lld", &n, &p) != 2) return 0;

    // inv[i] = inverse of i modulo p
    vector<int> inv(n + 1);
    if (n >= 1) inv[1] = 1;

    // inv[i] = -(p / i) * inv[p % i] (mod p)
    for (int i = 2; i <= n; i++) {
        inv[i] = (int)((p - p / i) * (long long)inv[(int)(p % i)] % p);
    }

    for (int i = 1; i <= n; i++) writeInt(inv[i]);
    flushOut();
    return 0;
}
