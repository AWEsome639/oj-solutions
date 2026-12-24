#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int BUFSIZE = 1 << 20;
static char fbuf[BUFSIZE];
static int fidx = 0, fsize = 0;
static inline char readChar() {
    if (fidx >= fsize) { fsize = (int)fread(fbuf, 1, BUFSIZE, stdin); fidx = 0; if (fsize <= 0) return 0; }
    return fbuf[fidx++];
}
static inline int nextInt() {
    char c;
    do { c = readChar(); if (!c) return 0; } while (c <= ' ');
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = readChar(); }
    return x;
}
int main() {
    int N = nextInt();
    long long M = nextInt();
    if (N <= 0) return 0;
    vector<int> h(N);
    int hi = 0;
    for (int i = 0; i < N; ++i) { h[i] = nextInt(); if (h[i] > hi) hi = h[i]; }
    long long lo = 0;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        long long wood = 0;
        for (int i = 0; i < N; ++i) if (h[i] > mid) { wood += h[i] - mid; if (wood >= M) break; }
        if (wood >= M) lo = mid; else hi = (int)mid - 1;
    }
    printf("%lld\n", lo);
    return 0;
}
