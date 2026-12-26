#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static unsigned long long readULL() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; } } while (c <= ' ');
    unsigned long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (unsigned long long)(c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}
static int readInt() { return (int)readULL(); }

int main() {
    int N = readInt();
    if (N <= 0) return 0;
    unsigned long long orAll = 0, andAll = ~0ULL;
    for (int i = 0; i < N; i++) {
        unsigned long long x = readULL();
        orAll |= x;
        andAll &= x;
    }
    unsigned long long ans = orAll & ~andAll;
    printf("%llu\n", ans);
    return 0;
}
