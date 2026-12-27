#include <bits/stdc++.h>

// Fast input / output for large T.
// F(N) = 2*N*N - N + 1

static const size_t IN_BUF = 1 << 20;
static const size_t OUT_BUF = 1 << 20;

static char inBuf[IN_BUF];
static size_t inPos = 0, inLen = 0;

static inline int gc() {
    if (inPos == inLen) {
        inLen = fread(inBuf, 1, IN_BUF, stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static inline bool readLL(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-' && c != '+') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    else if (c == '+') { c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (long long)(c - '0');
        c = gc();
    }
    out = neg ? -v : v;
    return true;
}

static char outBuf[OUT_BUF];
static size_t outPos = 0;

static inline void flushOut() {
    if (outPos > 0) {
        fwrite(outBuf, 1, outPos, stdout);
        outPos = 0;
    }
}

static inline void putCh(char ch) {
    if (outPos == OUT_BUF) flushOut();
    outBuf[outPos++] = ch;
}

static inline void writeLL(long long v) {
    if (v < 0) {
        putCh('-');
        // handle magnitude carefully (values here are non-negative anyway)
        unsigned long long m = 0ULL;
        if (v == std::numeric_limits<long long>::min()) {
            m = (unsigned long long)std::numeric_limits<long long>::max() + 1ULL;
        } else {
            m = (unsigned long long)(-(v + 1)) + 1ULL;
        }
        char tmp[24];
        int n = 0;
        while (m > 0) { tmp[n++] = char('0' + (int)(m % 10ULL)); m /= 10ULL; }
        while (n > 0) putCh(tmp[--n]);
        return;
    }
    unsigned long long m = (unsigned long long)v;
    char tmp[24];
    int n = 0;
    if (m == 0ULL) tmp[n++] = '0';
    while (m > 0) { tmp[n++] = char('0' + (int)(m % 10ULL)); m /= 10ULL; }
    while (n > 0) putCh(tmp[--n]);
}

int main() {
    long long t;
    if (!readLL(t)) {
        return 0;
    }
    for (long long i = 0; i < t; ++i) {
        long long n;
        if (!readLL(n)) break;
        long long res = 2LL * n * n - n + 1LL;
        writeLL(res);
        putCh('\n');
    }
    flushOut();
    return 0;
}
