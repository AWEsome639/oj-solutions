// Hydro loj#P162 "Fast Power 2"  (site display id 15182)
//   input : line 1 -> x, n ;  line 2 -> n exponents a_i
//   output: x^{a_i} mod p for every i, space separated on one line
//   limits: 1 <= n <= 5*10^6 ,  1 <= x, a_i < p,  p = 998244352 = 2^23 * 7 * 17
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Naive "binary power per query" costs O(log a) = 30 modular multiplications
// per element, i.e. 1.5*10^8 64-bit modmuls for the largest input.  The site
// history shows plenty of Time-Exceeded verdicts on this task, so that road is
// not taken.
//
// Key observation: the BASE x is the same for all queries, only the exponent
// varies.  Therefore write the exponent in base B = 2^15:
//
//      a = (a >> 15) * B + (a & (B-1)),      a < p < 2^30
//
// so with
//      low [i] = x^i        mod p   for 0 <= i < B
//      high[j] = x^{j*B}    mod p   for 0 <= j < B
// we get, by the multiplicativity of powers,
//
//      x^a = low[a & (B-1)] * high[a >> 15]   (mod p)
//
// One single modular multiplication answers one query.  Both tables are built
// with B-1 multiplications each (high[] by repeatedly multiplying by x^B), so
// the total work is
//
//      O(B + n) = O(sqrt(p) + n)  modular multiplications  and
//      O(B)      = O(sqrt(p))     64-bit words of memory,
//
// which is ~5*10^6 products instead of ~1.5*10^8.
//
// Why the products do not overflow: every kept residue is < p < 2^30, hence a
// product is < 2^60 and fits comfortably in unsigned 64 bit (and even in
// signed 64 bit).  No __int128 and no modular-multiplication trickery needed.
//
// Why no exponent reduction (Euler / Fermat) is applied: p = 2^23*7*17 is
// composite, so the group of units modulo p has order
// lambda(p) = lcm(2^21, 6, 16) = 6291456, which does NOT divide p-1.  Reducing
// a modulo p-1 would therefore be wrong, and x need not be invertible at all
// (x may be even).  The table split above is valid for every base, invertible
// or not, because it never divides.
//
// Index bound: a <= p-1 = 998244351 gives a >> 15 <= 30463 < B = 32768, so the
// high[] index always stays inside the table.  A defensive fallback (plain
// binary exponentiation) is kept in case a judge file ever violates a_i < p.
//
// I/O: 5*10^6 numbers in, 5*10^6 numbers out (up to ~55 MB each way), so input
// parsing and output formatting are done by hand on top of fread/fwrite; only
// standard headers are used.

#include <cstdio>

typedef unsigned long long u64;

static const u64 P = 998244352ULL;  // = 2^23 * 7 * 17
static const int SH = 15;           // B = 2^15
static const int B = 1 << SH;       // 32768
static const u64 BMASK = (u64)(B - 1);

static u64 low[B];   // low[i]  = x^i     mod P
static u64 high[B];  // high[j] = x^(j*B) mod P

// ---------------------------------------------------------------- fast input
struct Reader {
    static const int CAP = 1 << 22;
    char buf[CAP];
    int len, pos;
    Reader() : len(0), pos(0) {}
    bool refill() {
        len = (int)fread(buf, 1, CAP, stdin);
        pos = 0;
        return len > 0;
    }
    // next non-negative integer, skipping any non-digit bytes
    u64 next() {
        while (true) {
            if (pos >= len && !refill()) return 0;
            char c = buf[pos];
            if (c >= '0' && c <= '9') break;
            ++pos;
        }
        u64 v = 0;
        while (true) {
            if (pos >= len && !refill()) return v;
            char c = buf[pos];
            if (c < '0' || c > '9') break;
            v = v * 10 + (u64)(c - '0');
            ++pos;
        }
        return v;
    }
};

// --------------------------------------------------------------- fast output
struct Writer {
    static const int CAP = 1 << 22;
    char buf[CAP];
    int pos;
    Writer() : pos(0) {}
    void flush() {
        if (pos > 0) {
            fwrite(buf, 1, (size_t)pos, stdout);
            pos = 0;
        }
    }
    void putChar(char c) {
        if (pos >= CAP) flush();
        buf[pos++] = c;
    }
    void putNum(u64 v) {
        char tmp[24];
        int t = 0;
        if (v == 0) tmp[t++] = '0';
        while (v > 0) {
            tmp[t++] = (char)('0' + (int)(v % 10));
            v /= 10;
        }
        while (t > 0) putChar(tmp[--t]);
    }
};

// plain binary exponentiation, used only by the defensive fallback branch
static u64 powmod(u64 b, u64 e) {
    u64 r = 1 % P;
    b %= P;
    while (e > 0) {
        if (e & 1ULL) r = r * b % P;
        b = b * b % P;
        e >>= 1;
    }
    return r;
}

int main() {
    static Reader in;  // static: 4 MB buffer must not live on the stack
    static Writer out; // static: 4 MB buffer must not live on the stack

    u64 x = in.next();
    u64 n = in.next();

    // build the two half-tables
    low[0] = 1 % P;
    for (int i = 1; i < B; ++i) low[i] = low[i - 1] * x % P;  // x^i
    u64 xB = low[B - 1] * x % P;                              // x^B
    high[0] = 1 % P;
    for (int j = 1; j < B; ++j) high[j] = high[j - 1] * xB % P;  // x^(j*B)

    for (u64 i = 0; i < n; ++i) {
        u64 a = in.next();
        u64 v;
        if ((a >> SH) < (u64)B) {
            v = low[a & BMASK] * high[a >> SH] % P;  // ~one multiplication
        } else {
            v = powmod(x, a);  // unreachable under the stated constraints
        }
        if (i > 0) out.putChar(' ');
        out.putNum(v);
    }
    out.putChar('\n');
    out.flush();
    return 0;
}
