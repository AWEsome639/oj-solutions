#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;
typedef unsigned __int128 u128;

/* ---------------- fast io ---------------- */

static char inBuf[1 << 16];
static int inLen = 0, inPos = 0;

static inline int readChar() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static u64 readU64() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    u64 v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (u64)(c - '0');
        c = readChar();
    }
    return v;
}

static char outBuf[1 << 16];
static int outPos = 0;

static inline void outFlush() {
    if (outPos > 0) {
        fwrite(outBuf, 1, (size_t)outPos, stdout);
        outPos = 0;
    }
}

static inline void outChar(char c) {
    if (outPos == (int)sizeof(outBuf)) outFlush();
    outBuf[outPos++] = c;
}

static void outStr(const char *s) {
    while (*s) outChar(*s++);
}

static void outU64(u64 v) {
    char tmp[24];
    int len = 0;
    if (v == 0) tmp[len++] = '0';
    while (v) {
        tmp[len++] = (char)('0' + (int)(v % 10));
        v /= 10;
    }
    while (len) outChar(tmp[--len]);
}

/* ---------------- arithmetic helpers ---------------- */

static u64 rngState = 0x243F6A8885A308D3ULL;

static inline u64 nextRand() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 7;
    rngState ^= rngState << 17;
    return rngState;
}

static inline u64 mulMod(u64 a, u64 b, u64 m) {
    return (u64)((u128)a * (u128)b % (u128)m);
}

static u64 gcdU64(u64 a, u64 b) {
    if (a == 0) return b;
    if (b == 0) return a;
    int shift = 0;
    while (((a | b) & 1ULL) == 0) {
        a >>= 1;
        b >>= 1;
        ++shift;
    }
    while ((a & 1ULL) == 0) a >>= 1;
    do {
        while ((b & 1ULL) == 0) b >>= 1;
        if (a > b) {
            u64 t = a;
            a = b;
            b = t;
        }
        b -= a;
    } while (b != 0);
    return a << shift;
}

static u64 powMod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1ULL) r = mulMod(r, a, m);
        a = mulMod(a, a, m);
        e >>= 1;
    }
    return r;
}

/* deterministic Miller-Rabin, bases valid for all n < 2^64 */
static bool isPrime(u64 n) {
    if (n < 4) return n == 2 || n == 3;
    if ((n & 1ULL) == 0) return false;
    u64 d = n - 1;
    int s = 0;
    while ((d & 1ULL) == 0) {
        d >>= 1;
        ++s;
    }
    static const u64 bases[7] = {2ULL, 325ULL, 9375ULL, 28178ULL,
                                 450775ULL, 9780504ULL, 1795265022ULL};
    for (int i = 0; i < 7; ++i) {
        u64 a = bases[i] % n;
        if (a == 0) continue;
        u64 x = powMod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool witness = true;
        for (int j = 1; j < s; ++j) {
            x = mulMod(x, x, n);
            if (x == n - 1) {
                witness = false;
                break;
            }
        }
        if (witness) return false;
    }
    return true;
}

/* Pollard-Brent, returns a non trivial factor of composite n */
static u64 pollard(u64 n) {
    if ((n & 1ULL) == 0) return 2;
    for (;;) {
        u64 c = nextRand() % (n - 1) + 1;
        u64 y = nextRand() % n;
        const u64 m = 128;
        u64 g = 1, r = 1, q = 1, x = 0, ys = 0;
        while (g == 1) {
            x = y;
            for (u64 i = 0; i < r; ++i) {
                y = mulMod(y, y, n) + c;
                if (y >= n) y -= n;
            }
            u64 k = 0;
            while (k < r && g == 1) {
                ys = y;
                u64 lim = m < r - k ? m : r - k;
                for (u64 i = 0; i < lim; ++i) {
                    y = mulMod(y, y, n) + c;
                    if (y >= n) y -= n;
                    u64 diff = x > y ? x - y : y - x;
                    q = mulMod(q, diff, n);
                }
                g = gcdU64(q, n);
                k += lim;
            }
            r <<= 1;
        }
        if (g == n) {
            do {
                ys = mulMod(ys, ys, n) + c;
                if (ys >= n) ys -= n;
                u64 diff = x > ys ? x - ys : ys - x;
                g = gcdU64(diff, n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}

static u64 bestPrime;

static void factorRec(u64 n) {
    if (n <= 1 || n <= bestPrime) return;
    if (isPrime(n)) {
        bestPrime = n;
        return;
    }
    u64 d = pollard(n);
    factorRec(d);
    factorRec(n / d);
}

int main() {
    static const int small[15] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
    int t = (int)readU64();
    for (int tc = 0; tc < t; ++tc) {
        u64 n = readU64();
        if (isPrime(n)) {
            outStr("Prime\n");
            continue;
        }
        bestPrime = 1;
        u64 rest = n;
        for (int i = 0; i < 15; ++i) {
            u64 p = (u64)small[i];
            while (rest % p == 0) {
                rest /= p;
                bestPrime = p;
            }
        }
        if (rest > 1) factorRec(rest);
        outU64(bestPrime);
        outChar('\n');
    }
    outFlush();
    return 0;
}
