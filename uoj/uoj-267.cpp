// UOJ #267 【清华集训2016】魔法小程序
// Recover b from c:  c[i] = sum_{j: j \preceq i} b[j]   (digit-wise <= in mixed radix a[])
// Mixed-radix digits: d_z(x) = (x / P_z) % a[z], P_z = prod_{t<z} a[t]; plus final quotient x / P_m.
// R(i,j) := 魔法(i,j,0) = (forall z: d_z(i)>=d_z(j)) && (i/P_m >= j/P_m)
// => c = zeta-transform of b over a product of chains (a down-set since indices 0..n-1 are
//    a prefix of the mixed-radix enumeration).  Inversion = per-dimension difference passes.
// Effective dimensions: only a[z]>=2 with P_z <= n-1 matter  (a[z]==1 is a no-op:
//    x%1 == y%1 == 0 always, and x/1 == x).  Count <= log2(n)+1 <= 21.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>

static const int INBUF = 1 << 16;
static char ibuf[INBUF];
static int ipos = 0, ilen = 0;

static inline int nextch() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, INBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

// returns false on EOF
static bool readInt(long long &out) {
    int c = nextch();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = nextch();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = nextch(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = nextch(); }
    out = neg ? -v : v;
    return true;
}

static const int OUTBUF = 1 << 20;
static char obuf[OUTBUF];
static int opos = 0;

static inline void oflush() {
    if (opos) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
}
static inline void putch(char ch) {
    if (opos == OUTBUF) oflush();
    obuf[opos++] = ch;
}
static void putLL(long long v) {
    if (v < 0) { putch('-'); }
    unsigned long long u = (v < 0) ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
    char tmp[24];
    int t = 0;
    do { tmp[t++] = (char)('0' + (int)(u % 10)); u /= 10; } while (u);
    while (t) putch(tmp[--t]);
}

int main() {
    long long m;
    if (!readInt(m)) return 0;
    std::vector<long long> a((size_t)m);
    for (long long z = 0; z < m; ++z) {
        if (!readInt(a[(size_t)z])) return 0;
    }
    long long n;
    if (!readInt(n)) return 0;
    std::vector<long long> c((size_t)n);
    for (long long i = 0; i < n; ++i) {
        if (!readInt(c[(size_t)i])) return 0;
    }

    // ---- build effective dimensions ----
    std::vector<long long> stride;  // P_z
    std::vector<long long> base;    // modulus of digit z (final quotient dim: no wrap in range)
    long long P = 1;
    for (long long z = 0; z < m; ++z) {
        if (P > n - 1) break;          // all digits 0, final quotient 0 too => no constraint
        if (a[(size_t)z] >= 2) {
            stride.push_back(P);
            base.push_back(a[(size_t)z]);
            P *= a[(size_t)z];         // <= (n-1)*1e9 fits in int64
        }
    }
    if (P <= n - 1) {                  // final comparison i/P_m >= j/P_m is a real dimension
        stride.push_back(P);
        base.push_back((n - 1) / P + 1);
    }

    // ---- Mobius inversion: per dimension, f[i] -= f[i-P] when digit_z(i) >= 1 ----
    // iterate i descending so that f[i-P] still holds this pass's input value
    for (size_t k = 0; k < stride.size(); ++k) {
        const long long Pz = stride[k], B = base[k];
        for (long long i = n - 1; i >= Pz; --i) {
            if ((i / Pz) % B != 0) c[(size_t)i] -= c[(size_t)(i - Pz)];
        }
    }

    // ---- output: m / a[] / n / b[] ----
    putLL(m); putch('\n');
    for (long long z = 0; z < m; ++z) {
        if (z) putch(' ');
        putLL(a[(size_t)z]);
    }
    putch('\n');
    putLL(n); putch('\n');
    for (long long i = 0; i < n; ++i) {
        if (i) putch(' ');
        putLL(c[(size_t)i]);
    }
    putch('\n');
    oflush();
    return 0;
}
