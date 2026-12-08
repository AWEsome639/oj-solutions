// LOJ 6500 "Operation" (Yali Camp 2018 Day2). API id 6500, displayId 6500.
//
// Task: 0/1 string a[0..n-1]; m independent queries [L,R] (1-indexed).
// In one operation pick a length-k sub-window fully inside [L,R] and flip it.
// Answer: minimum number of flips to turn a[L..R] into all zeros, or -1.
//
// Model (difference array).
//   For a query put virtual zeros just outside: a'[L-2] = a'[R] = 0 (0-indexed
//   positions L-1..R-1 are the segment).  Define the difference block
//       d[i] = a'[i] xor a'[i-1],  i in [L-1, R]
//   (length len+1).  All a' zero <=> all d zero.  Flipping window [y, y+k-1]
//   toggles exactly d[y] and d[y+k] (interior terms cancel pairwise).
//   Hence one operation toggles two positions of the SAME residue class mod k
//   at distance exactly k.  Classes are independent binary strings where an
//   operation flips an adjacent pair; to clear a class whose ones sit at
//   p1<p2<...<p2t the minimum is (p2-p1)+(p4-p3)+... (in position units),
//   and it is possible iff the count is even.  Sum over classes, divide by k.
//
// O(1) queries.
//   b[i] = a[i] xor a[i-1] (global, a[-1]=a[n]=0), i in [0,n].
//   For query block [l,r] = [L-1, R] we have d = b except
//       d[l] = b[l] xor a[l-1],  d[r] = b[r] xor a[r]   (a[n]=0 sentinel).
//   For every position i keep cnt[i] = #ones of class i%k in b[0..i] and
//   Cum[i] = alternating sum of those ones' positions (+,-,+,- by ordinal).
//   W[i] = sum over classes of (-1)^{cnt} * Cum at the class's last position
//   <= i.  Then W[r]-W[l-1] = sum over classes of
//   [(-1)^{b_c}Cum(b_c) - (-1)^{a_c}Cum(a_c)] = sum of alternating sums of the
//   class-ones inside the block, so the total flip count is minus that sum,
//   after repairing the (at most two) classes touched by the endpoint flips.
//   An endpoint is the extreme element of its class inside the block, so a
//   toggle there is O(1): front toggle S <- p - S, back toggle
//   S <- S + (-1)^T * p (T = size before toggling).
//   Feasibility needs every class count even; checked with two independent
//   64-bit XOR hashes over class parities (Monte-Carlo, error 2^-128/query).
//
// Complexity: O(n + m) time, O(n) memory.  Pure ASCII.

#include <cstdio>
#include <cstdint>

static const int MAXN = 2000005;

static char a[MAXN];
static unsigned char b[MAXN];
static int cnt[MAXN];
static long long Cum[MAXN], W[MAXN];
static unsigned long long hp1[MAXN], hp2[MAXN];

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int rdInt() {
    int c = gc();
    while (c < '0' || c > '9') { if (c < 0) return -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline int rdBit() {
    int c = gc();
    while (c != '0' && c != '1') { if (c < 0) return -1; c = gc(); }
    return c - '0';
}

static inline unsigned long long sm64(unsigned long long x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}
static inline unsigned long long rA(int c) {
    return sm64(0x243F6A8885A308D3ULL + (unsigned long long)c);
}
static inline unsigned long long rB(int c) {
    return sm64(0x13198A2E03707344ULL + (unsigned long long)c * 0x9E3779B97F4A7C15ULL);
}

static char obuf[1 << 22];
static int opos = 0;
static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
static inline void putLL(long long x) {
    if (opos > (1 << 22) - 32) flushOut();
    if (x < 0) { obuf[opos++] = '-'; x = -x; }
    char tmp[24];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    int n = rdInt();
    if (n < 0) return 0;
    int k = rdInt();
    int m = rdInt();
    for (int i = 0; i < n; i++) a[i] = (char)rdBit();
    a[n] = 0;

    b[0] = (unsigned char)a[0];
    for (int i = 1; i < n; i++) b[i] = (unsigned char)(a[i] ^ a[i - 1]);
    b[n] = (unsigned char)a[n - 1];

    for (int i = 0; i <= n; i++) {
        int p = (i >= k) ? i - k : -1;
        int pc = (p >= 0) ? cnt[p] : 0;
        long long pcu = (p >= 0) ? Cum[p] : 0;
        cnt[i] = pc + (b[i] ? 1 : 0);
        long long cu = pcu;
        if (b[i]) cu += ((cnt[i] & 1) ? (long long)i : -(long long)i);
        Cum[i] = cu;
        long long ti = (cnt[i] & 1) ? -cu : cu;
        long long to = 0;
        if (p >= 0) to = (cnt[p] & 1) ? -Cum[p] : Cum[p];
        W[i] = ((i > 0) ? W[i - 1] : 0) + ti - to;
        unsigned long long h1 = (i > 0) ? hp1[i - 1] : 0ULL;
        unsigned long long h2 = (i > 0) ? hp2[i - 1] : 0ULL;
        if (b[i]) {
            int c = i % k;
            h1 ^= rA(c);
            h2 ^= rB(c);
        }
        hp1[i] = h1;
        hp2[i] = h2;
    }

    for (int qi = 0; qi < m; qi++) {
        int L = rdInt();
        int R = rdInt();
        int l = L - 1;
        int r = R;                 /* block is [l, r] */
        int fl = (l > 0) ? (int)a[l - 1] : 0;
        int fr = (int)a[r];
        int c1 = l % k;
        int c2 = r % k;

        unsigned long long h1 = hp1[r] ^ ((l > 0) ? hp1[l - 1] : 0ULL);
        unsigned long long h2 = hp2[r] ^ ((l > 0) ? hp2[l - 1] : 0ULL);
        if (fl) { h1 ^= rA(c1); h2 ^= rB(c1); }
        if (fr) { h1 ^= rA(c2); h2 ^= rB(c2); }
        if (h1 != 0ULL || h2 != 0ULL) { putLL(-1); continue; }

        long long total = -((long long)W[r] - ((l > 0) ? (long long)W[l - 1] : 0LL));

        int cs[2];
        int nc = 0;
        if (fl && fr && c1 == c2) {
            cs[nc++] = c1;
        } else {
            if (fl) cs[nc++] = c1;
            if (fr) cs[nc++] = c2;
        }

        /* remove the raw (unmodified) contribution of the touched classes */
        for (int t = 0; t < nc; t++) {
            int c = cs[t];
            long long ac = 0, Ca = 0, bc = 0, Cb = 0;
            if (l - 1 >= c) {
                int x0 = c + ((l - 1 - c) / k) * k;
                ac = cnt[x0];
                Ca = Cum[x0];
            }
            if (r >= c) {
                int x1 = c + ((r - c) / k) * k;
                bc = cnt[x1];
                Cb = Cum[x1];
            }
            long long P = ((bc & 1) ? -Cb : Cb) - ((ac & 1) ? -Ca : Ca);
            total += P;
        }

        /* add the repaired contribution (endpoint toggles are O(1)) */
        for (int t = 0; t < nc; t++) {
            int c = cs[t];
            long long ac = 0, Ca = 0, bc = 0, Cb = 0;
            if (l - 1 >= c) {
                int x0 = c + ((l - 1 - c) / k) * k;
                ac = cnt[x0];
                Ca = Cum[x0];
            }
            if (r >= c) {
                int x1 = c + ((r - c) / k) * k;
                bc = cnt[x1];
                Cb = Cum[x1];
            }
            long long S = (ac & 1) ? (Ca - Cb) : (Cb - Ca);
            long long T = bc - ac;
            if (fl && c == c1) {
                S = (long long)l - S;
                T += b[l] ? -1 : 1;
            }
            if (fr && c == c2) {
                S += ((T & 1) ? -(long long)r : (long long)r);
                T += b[r] ? -1 : 1;
            }
            total += -S;
        }

        putLL(total / k);
    }
    flushOut();
    return 0;
}
