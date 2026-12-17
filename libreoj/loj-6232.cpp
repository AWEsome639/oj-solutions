// LOJ 6232 "Naughty Problem Enhanced Edition"
// Previous solution allocated an open-addressing hash table of 1<<22 slots
// (key 8B + parity 1B = 36MB), while the memory limit is only 1MB -> MLE.
// Root cause (model error): it assumed all distinct values must be stored to
// cancel pairs. Actually even-frequency values cancel by XOR automatically.
// New model: random hash sketches of the k odd-frequency values over GF(2).
// Each odd y=x+1 contributes token(y) = y | (f30(y) << 34) (the +1 handles x=0);
// R independent multiplicative hashes XOR the token into P buckets. Values with
// even frequency cancel (same token XORed an even number of times = 0), so a
// bucket whose parity contribution comes from exactly one odd value equals its
// token and is verified by the 30-bit checksum. R independent tables make the
// probability that an odd value collides in all R tables negligible.
// Memory: 13*2048*8 ~= 213KB plus an 8KB read buffer (well under 1MB).
// Time: O(nR).
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <unistd.h>

typedef unsigned long long u64;
typedef unsigned int u32;

static const int R = 13;
static const int P = 2048;
static const int SHIFT = 53; // 64 - 11, P = 2^11

static u64 tab[R][P];
static u64 ans[520];
static char ibuf[1 << 13];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)read(0, ibuf, sizeof(ibuf));
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static u64 readu() {
    int c;
    do { c = gc(); } while (c >= 0 && c <= 32);
    u64 v = 0;
    while (c > 32) {
        v = v * 10 + (u64)(c - '0');
        c = gc();
    }
    return v;
}

static inline u64 splitmix(u64 x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static u64 A[R];

static inline u32 f30(u64 y) {
    u64 h = splitmix(y ^ 0x51ed270b3a1c6f95ULL);
    return (u32)(h >> 34);
}

int main() {
    for (int j = 0; j < R; j++) {
        A[j] = splitmix(0x123456789abcdef0ULL + (u64)j * 0x9e3779b97f4a7c15ULL) | 1ULL;
    }
    u64 nv = readu(), kv = readu();
    int n = (int)nv;
    (void)kv;
    for (int i = 0; i < n; i++) {
        u64 x = readu();
        u64 y = x + 1;
        u64 tok = y | ((u64)f30(y) << 34);
        for (int j = 0; j < R; j++) {
            u64 b = (y * A[j]) >> SHIFT;
            tab[j][b] ^= tok;
        }
    }
    const u64 MASK34 = (1ULL << 34) - 1;
    int cnt = 0;
    for (int j = 0; j < R; j++) {
        for (int b = 0; b < P; b++) {
            u64 w = tab[j][b];
            if (!w) continue;
            u64 y = w & MASK34;
            if (y && f30(y) == (u32)(w >> 34)) {
                u64 x = y - 1;
                int found = 0;
                for (int t = 0; t < cnt; t++) if (ans[t] == x) { found = 1; break; }
                if (!found && cnt < 520) ans[cnt++] = x;
            }
        }
    }
    for (int i = 1; i < cnt; i++) {
        u64 v = ans[i];
        int j = i - 1;
        while (j >= 0 && ans[j] > v) { ans[j + 1] = ans[j]; j--; }
        ans[j + 1] = v;
    }
    char obuf[8192];
    int olen = 0;
    for (int i = 0; i < cnt; i++) {
        char tmp[32];
        int tl = 0;
        u64 v = ans[i];
        if (v == 0) tmp[tl++] = '0';
        while (v) { tmp[tl++] = (char)('0' + v % 10); v /= 10; }
        if (olen + tl + 2 > (int)sizeof(obuf)) { write(1, obuf, olen); olen = 0; }
        while (tl > 0) obuf[olen++] = tmp[--tl];
        obuf[olen++] = '\n';
    }
    if (olen) write(1, obuf, olen);
    return 0;
}
