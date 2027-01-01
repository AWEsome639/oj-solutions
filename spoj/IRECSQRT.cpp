#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;
typedef unsigned __int128 u128;

static u64 MOD;

static inline u64 mm(u64 a, u64 b) { return (u64)((u128)a * b % MOD); }
static inline u64 ad(u64 a, u64 b) {
    u64 s = a + b;
    if (s < a) s += (u64)(0ULL - MOD);
    else if (s >= MOD) s -= MOD;
    return s;
}

// Affine block: 3x3 transition written as [[B, d], [0, 1]] with B 2x2, d 2x1.
// compose (B1,d1) = (B1,d1) * (B2,d2)
static inline void compose(u64 B1[4], u64 d1[2], const u64 B2[4], const u64 d2[2]) {
    u64 t0 = ad(mm(B1[0], B2[0]), mm(B1[1], B2[2]));
    u64 t1 = ad(mm(B1[0], B2[1]), mm(B1[1], B2[3]));
    u64 t2 = ad(mm(B1[2], B2[0]), mm(B1[3], B2[2]));
    u64 t3 = ad(mm(B1[2], B2[1]), mm(B1[3], B2[3]));
    u64 e0 = ad(ad(mm(B1[0], d2[0]), mm(B1[1], d2[1])), d1[0]);
    u64 e1 = ad(ad(mm(B1[2], d2[0]), mm(B1[3], d2[1])), d1[1]);
    B1[0] = t0; B1[1] = t1; B1[2] = t2; B1[3] = t3;
    d1[0] = e0; d1[1] = e1;
}

// ---- fast input / output ----
static char ibuf[1 << 16], obuf[1 << 16];
static int ipos = 0, ilen = 0, opos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline u64 readU64() {
    int c = gc();
    while (c < '0' || c > '9') {
        if (c == -1) return 0;
        c = gc();
    }
    u64 x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (u64)(c - '0'); c = gc(); }
    return x;
}

static inline void writeU64(u64 v) {
    if (opos > (1 << 16) - 32) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    char tmp[24];
    int n = 0;
    if (v == 0) tmp[n++] = '0';
    while (v) { tmp[n++] = char('0' + (int)(v % 10)); v /= 10; }
    while (n) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

int main() {
    u64 T = readU64();
    while (T--) {
        u64 n = readU64();
        u64 m = readU64();
        MOD = m;
        u64 one = 1 % m, two = 2 % m, six = 6 % m, neight = (m - (8 % m)) % m;
        if (n == 0) { writeU64(one); continue; }
        if (n == 1) { writeU64(two); continue; }
        u64 Rb[4] = {one, 0, 0, one};
        u64 Rd[2] = {0, 0};
        u64 Cb[4] = {six, neight, one, 0};
        u64 Cd[2] = {one, 0};
        u64 e = n - 1;
        while (e) {
            if (e & 1) compose(Rb, Rd, Cb, Cd);
            compose(Cb, Cd, Cb, Cd);
            e >>= 1;
        }
        // v = (a_1, a_0) = (2, 1)
        u64 v0 = ad(ad(mm(Rb[0], two), mm(Rb[1], one)), Rd[0]);
        writeU64(v0);
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
