#include <cstdio>

typedef unsigned long long ull;
typedef __int128 lll;

static ull readNum() {
    int c = getchar();
    while (c != EOF && (c < '0' || c > '9')) c = getchar();
    if (c == EOF) return 0;
    ull v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (ull)(c - '0'); c = getchar(); }
    return v;
}

static void print128(lll x) {
    if (x == 0) { putchar('0'); return; }
    char buf[64];
    int p = 0;
    while (x > 0) { buf[p++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (p > 0) putchar(buf[--p]);
}

int main() {
    ull n, k;
    int c = getchar();
    bool any = false;
    while (true) {
        if (c == EOF) break;
        if (c < '0' || c > '9') { c = getchar(); continue; }
        // parse n
        n = 0;
        while (c >= '0' && c <= '9') { n = n * 10 + (ull)(c - '0'); c = getchar(); }
        while (c != EOF && (c < '0' || c > '9')) c = getchar();
        if (c == EOF) break;
        k = 0;
        while (c >= '0' && c <= '9') { k = k * 10 + (ull)(c - '0'); c = getchar(); }

        ull m = n < k ? n : k;
        lll ans = (lll)k * (lll)n;
        ull i = 1;
        while (i <= m) {
            ull q = k / i;
            ull r = k / q;
            if (r > m) r = m;
            lll cnt = (lll)(r - i + 1);
            lll sumi = (lll)((lll)i + (lll)r) * cnt / 2;
            ans -= (lll)q * sumi;
            i = r + 1;
        }
        if (any) putchar('\n');
        print128(ans);
        any = true;
    }
    if (any) putchar('\n');
    return 0;
}
