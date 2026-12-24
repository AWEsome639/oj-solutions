#include <bits/stdc++.h>
using namespace std;
static const int BUFSIZE = 1 << 20;
static char fbuf[BUFSIZE];
static int fidx = 0, fsize = 0;
static inline char rc() {
    if (fidx >= fsize) { fsize = (int)fread(fbuf, 1, BUFSIZE, stdin); fidx = 0; if (fsize <= 0) return 0; }
    return fbuf[fidx++];
}
static inline int ni() {
    char c; do { c = rc(); if (!c) return -1; } while (c <= ' ');
    int x = 0; while (c > ' ') { x = x * 10 + (c - '0'); c = rc(); } return x;
}
int main() {
    string out;
    out.reserve(1 << 20);
    while (true) {
        int n = ni();
        if (n <= 0) break;
        int p = 1 << (31 - __builtin_clz((unsigned)n));
        int ans = 2 * (n - p);
        if (ans == 0) ans = n;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
