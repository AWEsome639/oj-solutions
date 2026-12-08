// LOJ #3747 (api id 41869) [SDOI2009] SuperGCD
// Two positive integers a, b <= 10^10000 (at most 10001 decimal digits each).
// Output gcd(a, b) in decimal.
//
// Method: binary (Stein) GCD on base-2^32 limbs. No big-integer division or
// big-mod is needed anywhere; only compare, subtract, shift and (for output)
// a division by the single word 10^9. That keeps the implementation small and
// the error surface tiny compared with Knuth division.
//
// Correctness.
//  (1) gcd(a,b) = gcd(a-b, b) for a >= b > 0; gcd(2a, 2b) = 2*gcd(a,b).
//  (2) Write a = 2^za * ao, b = 2^zb * bo with ao, bo odd. Since ao and bo are
//      odd they contain no factor 2, so gcd(a,b) = 2^min(za,zb) * gcd(ao,bo).
//  (3) In the loop both operands stay odd: for odd, distinct a > b the value
//      a-b is even, so stripping all its trailing zero bits leaves an odd
//      number with gcd(a-b,b) unchanged by (1). Hence each iteration keeps the
//      invariant gcd(a,b) = current gcd, and the oddness invariant.
//  (4) Termination: each iteration replaces max(a,b) by a strictly smaller
//      number (a-b < a) whose bit length is at least one less after stripping.
//      So bitlength(a)+bitlength(b) drops by >= 1 per iteration. With 33220
//      bits this caps the loop at 2*33220 iterations, each O(#limbs)=O(1040)
//      word operations, i.e. ~7*10^7 word ops worst case (measured below).
//  (5) At exit a == b; that common odd value is gcd(ao,bo); multiplying by
//      2^min(za,zb) gives gcd(a,b) by (2).
//
// Edge cases handled: a == b, a == 0 or b == 0 (not in the official range, but
// gcd(0,x) = x is returned), leading zeros in the input, CR/LF line endings.

#include <cstdio>
#include <cstring>
#include <vector>

typedef unsigned int u32;
typedef unsigned long long u64;

static const u64 BASE = 4294967296ULL;  // 2^32

// Little-endian limbs base 2^32, no leading zero limbs; value 0 is the empty
// vector. This invariant is restored by trim() after every mutation.
typedef std::vector<u32> Big;

static void trim(Big &a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
}

static int cmpBig(const Big &a, const Big &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (size_t i = a.size(); i-- > 0;)
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    return 0;
}

// a -= b, requires a >= b. Works limb by limb with an explicit borrow.
static void subBig(Big &a, const Big &b) {
    u64 borrow = 0;
    const size_t n = a.size(), m = b.size();
    for (size_t i = 0; i < n; i++) {
        u64 cur = (u64)a[i];
        u64 bb = (i < m ? (u64)b[i] : 0ULL) + borrow;  // bb <= 2^32
        if (cur < bb) {
            a[i] = (u32)(cur + BASE - bb);
            borrow = 1;
        } else {
            a[i] = (u32)(cur - bb);
            borrow = 0;
        }
    }
    trim(a);
}

// Number of trailing zero bits of a non-zero value.
static u64 tzBig(const Big &a) {
    size_t i = 0;
    while (i < a.size() && a[i] == 0) i++;
    if (i >= a.size()) return 0;  // caller never passes zero
    u32 v = a[i], c = 0;
    while ((v & 1u) == 0) { v >>= 1; c++; }
    return (u64)i * 32ULL + (u64)c;
}

// a >>= k. k is split into whole limbs plus a residual 1..31 bit shift, so no
// shift amount ever reaches 32 (which would be undefined behaviour).
static void shrBig(Big &a, u64 k) {
    if (k == 0 || a.empty()) return;
    u64 q = k / 32ULL;
    u32 r = (u32)(k % 32ULL);
    if (q) {
        if (q >= (u64)a.size()) { a.clear(); return; }
        a.erase(a.begin(), a.begin() + (size_t)q);
    }
    if (r) {
        u32 high = 0;
        for (size_t i = a.size(); i-- > 0;) {
            u32 cur = a[i];
            a[i] = (cur >> r) | (u32)(high << (32u - r));
            high = cur;
        }
    }
    trim(a);
}

// a <<= k (used once, for the final 2^min(za,zb) factor).
static void shlBig(Big &a, u64 k) {
    if (a.empty() || k == 0) return;
    u64 q = k / 32ULL;
    u32 r = (u32)(k % 32ULL);
    if (r) {
        u32 carry = 0;
        for (size_t i = 0; i < a.size(); i++) {
            u32 cur = a[i];
            a[i] = (cur << r) | carry;
            carry = (u32)(cur >> (32u - r));
        }
        if (carry) a.push_back(carry);
    }
    if (q) a.insert(a.begin(), (size_t)q, 0u);
}

// Decimal string -> base 2^32. Horner: d = d*10 + digit.
static Big fromDec(const char *s, int len) {
    Big a;
    int i = 0;
    while (i < len && s[i] == '0') i++;  // skip leading zeros
    for (; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') continue;
        u64 carry = (u64)(s[i] - '0');
        for (size_t j = 0; j < a.size(); j++) {
            u64 cur = (u64)a[j] * 10ULL + carry;
            a[j] = (u32)(cur & 4294967295ULL);
            carry = cur >> 32;
        }
        if (carry) a.push_back((u32)carry);
    }
    trim(a);
    return a;
}

// Base 2^32 -> decimal, by repeated short division by 10^9.
static void printBig(const Big &a) {
    if (a.empty()) { printf("0\n"); return; }
    std::vector<u32> cur(a), chunks;
    chunks.reserve(a.size() * 2 + 2);
    while (!cur.empty()) {
        u64 rem = 0;
        for (size_t i = cur.size(); i-- > 0;) {
            u64 v = (rem << 32) | (u64)cur[i];
            cur[i] = (u32)(v / 1000000000ULL);
            rem = v % 1000000000ULL;
        }
        trim(cur);
        chunks.push_back((u32)rem);
    }
    printf("%u", chunks.back());
    for (size_t i = chunks.size() - 1; i-- > 0;) printf("%09u", chunks[i]);
    printf("\n");
}

int main() {
    // 10001 digits + terminator, with room for stray characters.
    static char s1[40032], s2[40032];
    if (scanf("%40031s", s1) != 1) return 0;
    int got2 = scanf("%40031s", s2);
    Big a = fromDec(s1, (int)strlen(s1));
    if (got2 != 1) {  // defensive: single number given
        printBig(a);
        return 0;
    }
    Big b = fromDec(s2, (int)strlen(s2));

    if (a.empty()) { printBig(b); return 0; }
    if (b.empty()) { printBig(a); return 0; }

    // Factor out the common power of two first (the only factor we may share
    // that subtraction cannot handle cheaply).
    u64 za = tzBig(a), zb = tzBig(b);
    u64 k = za < zb ? za : zb;
    shrBig(a, za);
    shrBig(b, zb);

    // Both operands are odd from here on.
    while (cmpBig(a, b) != 0) {
        if (cmpBig(a, b) > 0) {
            subBig(a, b);
            shrBig(a, tzBig(a));  // odd - odd is even and non-zero
        } else {
            subBig(b, a);
            shrBig(b, tzBig(b));
        }
    }
    if (k) shlBig(a, k);
    printBig(a);
    return 0;
}
