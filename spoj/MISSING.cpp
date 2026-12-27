#include <bits/stdc++.h>

// Fast input: custom fread based scanner (N can be up to 1e7).

static const size_t BUFSZ = 1u << 20;
static char ibuf[BUFSZ];
static size_t ilen = 0;
static size_t ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

// Reads a signed integer; returns false on end of input.
static inline bool readLL(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = gc();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (long long)(c - '0');
        c = gc();
    }
    out = neg ? -x : x;
    return true;
}

int main() {
    long long n = 0, k = 0;
    if (!readLL(n)) return 0;
    if (!readLL(k)) return 0;

    // Sum of K, K+1, ..., K+N-1 equals N*(2K+N-1)/2.
    // The product is always even, so integer division is exact.
    long long total = n * (2 * k + n - 1) / 2;

    for (long long i = 0; i + 1 < n; ++i) {
        long long v = 0;
        if (!readLL(v)) break;
        total -= v;
    }

    printf("%lld\n", total);
    return 0;
}
