// SPOJ CRYPTO - Cryptography: read pairs of signed big integers until EOF,
// print A+B per line. base 1e9 limbs, fread token input, fwrite buffered output.
#include <cstdio>
#include <cstdint>
#include <vector>
#include <algorithm>

static const uint32_t BASE = 1000000000u;

// ---------- fast input ----------
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof ibuf, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static std::vector<char> digs;  // reusable per-token digit buffer (values 0..9)

// Read one integer token. Returns false on EOF. Handles sign, leading zeros,
// arbitrarily many digits. Limbs stored little-endian, no leading zero limbs.
static bool readBig(std::vector<uint32_t>& a, int& sign) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) return false;
    sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    else if (c == '+') { c = gc(); }
    digs.clear();
    bool started = false;
    while (c >= '0' && c <= '9') {
        if (started || c != '0') {
            digs.push_back((char)(c - '0'));
            started = true;
        }
        c = gc();
    }
    a.clear();
    if (digs.empty()) { a.push_back(0); sign = 1; return true; }
    // group decimal digits from the least significant end into 9-digit limbs
    int i = (int)digs.size();
    while (i > 0) {
        int j = i - 9; if (j < 0) j = 0;
        uint32_t v = 0;
        for (int k = j; k < i; ++k) v = v * 10 + (uint32_t)digs[k];
        a.push_back(v);
        i = j;
    }
    return true;
}

// ---------- big integer helpers (magnitudes, little-endian base 1e9) ----------
static int cmpAbs(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (int i = (int)a.size() - 1; i >= 0; --i)
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}

static void addMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b,
                   std::vector<uint32_t>& r) {
    size_t n = std::max(a.size(), b.size());
    r.resize(n);
    uint32_t carry = 0;
    for (size_t i = 0; i < n; ++i) {
        uint64_t s = carry;
        if (i < a.size()) s += a[i];
        if (i < b.size()) s += b[i];
        if (s >= BASE) { s -= BASE; carry = 1; } else carry = 0;
        r[i] = (uint32_t)s;
    }
    if (carry) r.push_back(1);
}

// requires |a| >= |b|
static void subMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b,
                   std::vector<uint32_t>& r) {
    r.resize(a.size());
    int64_t borrow = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        int64_t cur = (int64_t)a[i] - borrow - (i < b.size() ? (int64_t)b[i] : 0);
        if (cur < 0) { cur += BASE; borrow = 1; } else borrow = 0;
        r[i] = (uint32_t)cur;
    }
    while (r.size() > 1 && r.back() == 0) r.pop_back();
}

// ---------- buffered output ----------
static char obuf[1 << 20];
static size_t opos = 0;
static inline void flushOut() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void pc(char c) {
    if (opos == sizeof obuf) flushOut();
    obuf[opos++] = c;
}
static inline void writeNum(uint32_t v, int width) {
    char tmp[10];
    int len = 0;
    do { tmp[len++] = (char)('0' + v % 10); v /= 10; } while (v);
    for (int i = len; i < width; ++i) pc('0');
    while (len) pc(tmp[--len]);
}
static void writeBig(const std::vector<uint32_t>& r, int sign) {
    bool zero = (r.size() == 1 && r[0] == 0);
    if (sign < 0 && !zero) pc('-');
    writeNum(r.back(), 0);                       // top limb: no zero padding
    for (int i = (int)r.size() - 2; i >= 0; --i)   // rest: exactly 9 digits
        writeNum(r[i], 9);
    pc('\n');
}

int main() {
    std::vector<uint32_t> A, B, R;
    int sa, sb, sr;
    while (readBig(A, sa)) {
        if (!readBig(B, sb)) break;
        if (sa == sb) {
            addMag(A, B, R);
            sr = sa;
        } else {
            int c = cmpAbs(A, B);
            if (c == 0) { R.assign(1, 0); sr = 1; }
            else if (c > 0) { subMag(A, B, R); sr = sa; }
            else { subMag(B, A, R); sr = sb; }
        }
        if (R.size() == 1 && R[0] == 0) sr = 1;   // normalize -0 -> 0
        writeBig(R, sr);
    }
    flushOut();
    return 0;
}
