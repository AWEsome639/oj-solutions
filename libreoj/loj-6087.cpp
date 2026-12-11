#include <cstdio>

static unsigned char inbuf[1 << 15];
static int inLen = 0, inPos = 0;

static unsigned long long readU64() {
    unsigned long long x = 0;
    int c;
    for (;;) {
        if (inPos == inLen) {
            inLen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
            inPos = 0;
            if (inLen <= 0) return 0;
        }
        c = inbuf[inPos++];
        if (c >= '0' && c <= '9') break;
    }
    while (c >= '0' && c <= '9') {
        x = x * 10 + (unsigned)(c - '0');
        if (inPos == inLen) {
            inLen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
            inPos = 0;
            if (inLen <= 0) return x;
        }
        c = inbuf[inPos++];
    }
    return x;
}

int main() {
    int n = (int)readU64();
    int k = (int)readU64();
    unsigned long long allXor = 0;
    unsigned long long perBit[64] = {0};
    for (int i = 0; i < n; ++i) {
        unsigned long long v = readU64();
        allXor ^= v;
        unsigned long long t = v;
        while (t) {
            int b = __builtin_ctzll(t);
            perBit[b] ^= v;
            t &= t - 1;
        }
    }
    if (k == 1) {
        printf("%llu\n", allXor);
        return 0;
    }
    int b = __builtin_ctzll(allXor);
    unsigned long long p = perBit[b];
    unsigned long long q = allXor ^ p;
    if (p > q) { unsigned long long t = p; p = q; q = t; }
    printf("%llu %llu\n", p, q);
    return 0;
}
