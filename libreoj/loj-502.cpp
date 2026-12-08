// LOJ 502 - "ZQC's Screenshots" (LibreOJ beta Round)
//
// Model: message i is (u_i, M'_i) with M'_i < i and 0 meaning NIL, so the
// messages form a rooted tree (node 0 = NIL).  The multiset of senders of
// message i is the multiset of labels on the root..i path.
// For every i output:
//   -1                      if every label count on the path is 0 mod 3
//   c  (1 <= c <= n)        if exactly one label count is not 0 mod 3, c is it
//   -2                      otherwise
// Input is obfuscated: both numbers of line i are XOR-ed with lastans,
// using 32-bit signed integers.  n <= 1e6, m <= 2e6, 3000 ms, 128 MiB.
//
// Derivation (why random vectors over F_3 work):
// Assign to every sender c an independent uniform vector v_c in F_3^64.
// For a path let cnt_c be the number of occurrences of c and define
//      S = sum_c (cnt_c mod 3) * v_c      (componentwise arithmetic mod 3).
// When one more message by sender u is appended, its coefficient goes from
// r to (r+1) mod 3; over F_3 that is exactly adding v_u, including the wrap
// case 2 -> 0, because -2 == +1 (mod 3).  Hence S_i = S_{M'_i} + v_{u_i},
// a plain path sum, and no per-sender counter is needed.
// Invariants used by the answer:
//   * all coefficients 0    => S = 0 exactly.
//   * exactly one nonzero coefficient r (r in {1,2}) => S = r*v_c, i.e.
//     S equals v_c (r=1) or -v_c (r=2), found by a table lookup.
//   * at least two nonzero coefficients => S is uniform over F_3^64 once
//     the other vectors are fixed, so S lands in {0, v_c, -v_c for any c}
//     with probability at most (n+2)/3^64.  Union bound over all m answers
//     gives < 1e-26 for the real limits, so the scheme is exact in practice.
//
// Data layout: 64 components packed as two 2-bit digits per byte, 4 digits
// per byte, 8 bytes per 64-bit word (32 components per word).  Addition mod 3
// of two packed bytes is a 65536-entry lookup table (no carries, because each
// 2-bit field is handled independently); negation is a 256-entry table.
// Complexity: O(n + m) expected time (open-addressing table, load factor
// <= 0.48) and 72 MiB of static arrays: V 16 MiB, S 32 MiB, table 24 MiB.
//
// Compile: g++ -std=c++14 -O2 -o /tmp/loj502 loj-502.cpp

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <ctime>

static const int MAXN = 1000000 + 2;
static const int MAXM = 2000000 + 2;
static const int TBL = 1 << 21;          // 2097152 slots, load <= 0.48
static const uint32_t TMASK = TBL - 1;

static uint64_t V0[MAXN], V1[MAXN];      // sender vectors, 16 MiB
static uint64_t S0[MAXM], S1[MAXM];      // path sums, 32 MiB
static uint64_t HKEY[TBL];               // open addressing, 16 MiB
static uint32_t HVAL[TBL];               // 8 MiB

static uint8_t ADD[65536];               // byte-pair componentwise add mod 3
static uint8_t NEGB[256];                // componentwise negation in F_3
static uint8_t VBYTE[81];                // all bytes whose 4 digits are < 3

static char IBUF[1 << 20];
static size_t IPOS = 0, ILEN = 0;
static char OBUF[1 << 20];
static size_t OPOS = 0;

static uint64_t RS = 0x243F6A8885A308D3ULL;

static inline uint64_t rnd64(void) {
    RS ^= RS << 13;
    RS ^= RS >> 7;
    RS ^= RS << 17;
    return RS;
}

static inline int gc(void) {
    if (IPOS == ILEN) {
        ILEN = fread(IBUF, 1, sizeof(IBUF), stdin);
        IPOS = 0;
        if (ILEN == 0) return -1;
    }
    return (unsigned char)IBUF[IPOS++];
}

static inline int32_t rd32(void) {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    uint32_t neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    uint32_t x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10u + (uint32_t)(c - '0');
        c = gc();
    }
    if (neg) x = 0u - x;
    int32_t r;
    memcpy(&r, &x, sizeof(r));
    return r;
}

static inline void wc(char ch) {
    if (OPOS == sizeof(OBUF)) {
        fwrite(OBUF, 1, OPOS, stdout);
        OPOS = 0;
    }
    OBUF[OPOS++] = ch;
}

static inline void wInt(int32_t v) {
    if (v < 0) { wc('-'); v = -v; }
    char t[12];
    int tn = 0;
    if (v == 0) t[tn++] = '0';
    while (v > 0) { t[tn++] = (char)('0' + v % 10); v /= 10; }
    while (tn > 0) wc(t[--tn]);
}

static inline uint64_t addWord(uint64_t a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 8; i++) {
        uint32_t idx = (((uint32_t)(a >> (8 * i)) & 255u) << 8) |
                       ((uint32_t)(b >> (8 * i)) & 255u);
        r |= (uint64_t)ADD[idx] << (8 * i);
    }
    return r;
}

static inline uint64_t negWord(uint64_t a) {
    uint64_t r = 0;
    for (int i = 0; i < 8; i++)
        r |= (uint64_t)NEGB[(a >> (8 * i)) & 255u] << (8 * i);
    return r;
}

static inline uint64_t mix64(uint64_t x) {
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return x;
}

static inline uint64_t hkey_of(uint64_t a, uint64_t b) {
    uint64_t h = mix64(a) * 0x9e3779b97f4a7c15ULL + mix64(b);
    h ^= h >> 29;
    return h ? h : 1ULL;                 // 0 is the empty-slot marker
}

// Returns a sender c with (V0[c],V1[c]) == (a,b), or -1.
static inline int lookup(uint64_t a, uint64_t b, uint64_t h) {
    uint32_t p = (uint32_t)h & TMASK;
    for (;;) {
        uint64_t k = HKEY[p];
        if (k == 0) return -1;
        if (k == h) {
            uint32_t c = HVAL[p];
            if (V0[c] == a && V1[c] == b) return (int)c;
        }
        p = (p + 1) & TMASK;
    }
}

static inline void ins(uint64_t h, uint32_t c) {
    uint32_t p = (uint32_t)h & TMASK;
    while (HKEY[p] != 0) p = (p + 1) & TMASK;
    HKEY[p] = h;
    HVAL[p] = c;
}

static inline uint8_t rbyte(void) {
    uint64_t r = rnd64();
    unsigned idx = (unsigned)(((__uint128_t)r * 81u) >> 64);
    return VBYTE[idx];
}

int main(int argc, char **argv) {
    RS ^= (uint64_t)time(NULL) * 0x9E3779B97F4A7C15ULL;
    RS ^= (uint64_t)(uintptr_t)&RS;
    RS ^= (uint64_t)clock() * 0xD1B54A32D192ED03ULL;
    if (argc > 1) RS ^= (uint64_t)strtoull(argv[1], NULL, 10) * 0x94D049BB133111EBULL;

    for (int a = 0; a < 256; a++) {
        for (int b = 0; b < 256; b++) {
            int r = 0;
            for (int f = 0; f < 4; f++) {
                int x = (a >> (2 * f)) & 3;
                int y = (b >> (2 * f)) & 3;
                r |= ((x + y) % 3) << (2 * f);
            }
            ADD[(a << 8) | b] = (uint8_t)r;
        }
        int r = 0;
        for (int f = 0; f < 4; f++) {
            int x = (a >> (2 * f)) & 3;
            r |= ((3 - x) % 3) << (2 * f);
        }
        NEGB[a] = (uint8_t)r;
    }
    {
        int cnt = 0;
        for (int a = 0; a < 256; a++) {
            int ok = 1;
            for (int f = 0; f < 4; f++)
                if (((a >> (2 * f)) & 3) == 3) ok = 0;
            if (ok) VBYTE[cnt++] = (uint8_t)a;
        }
        // cnt == 81: every 4-digit vector over {0,1,2}
    }

    int n = (int)rd32();
    int m = (int)rd32();

    for (int c = 1; c <= n; c++) {
        uint64_t a = 0, b = 0;
        for (int i = 0; i < 8; i++) a |= (uint64_t)rbyte() << (8 * i);
        for (int i = 0; i < 8; i++) b |= (uint64_t)rbyte() << (8 * i);
        V0[c] = a;
        V1[c] = b;
    }
    for (int c = 1; c <= n; c++)
        ins(hkey_of(V0[c], V1[c]), (uint32_t)c);

    int32_t last = 0;
    for (int i = 1; i <= m; i++) {
        int32_t xu = rd32();
        int32_t xp = rd32();
        uint32_t u = (uint32_t)xu ^ (uint32_t)last;
        uint32_t par = (uint32_t)xp ^ (uint32_t)last;

        uint64_t a0 = S0[par], a1 = S1[par];
        a0 = addWord(a0, V0[u]);
        a1 = addWord(a1, V1[u]);
        S0[i] = a0;
        S1[i] = a1;

        int32_t ans;
        if ((a0 | a1) == 0) {
            ans = -1;
        } else {
            int c = lookup(a0, a1, hkey_of(a0, a1));
            if (c < 0) {
                uint64_t b0 = negWord(a0), b1 = negWord(a1);
                c = lookup(b0, b1, hkey_of(b0, b1));
            }
            ans = (c < 0) ? -2 : (int32_t)c;
        }
        last = ans;
        if (i > 1) wc('\n');
        wInt(ans);
    }
    if (OPOS) fwrite(OBUF, 1, OPOS, stdout);
    return 0;
}
