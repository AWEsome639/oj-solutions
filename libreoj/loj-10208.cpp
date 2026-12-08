// LOJ #10208 "SuperGCD" (source: SDOI 2009)
// Given A,B with 0 < A,B <= 10^10000, print gcd(A,B).
//
// Algorithm: binary (Stein) GCD on base-2^32 limb vectors.
//   gcd(a,b) = 2*gcd(a/2,b/2)        if a,b both even
//   gcd(a,b) = gcd(a/2,b)            if a even, b odd  (symmetric)
//   gcd(a,b) = gcd(|a-b|,b)          if both odd
// After stripping all common factors of two into `shift`, both numbers are
// odd and stay... they are kept odd by shifting the difference; the loop ends
// when the two odd values are equal, which is the odd part of the gcd.
// The answer is that value shifted left by `shift`.
//
// Correctness: the three rules above are the standard Stein identities;
// each step preserves the gcd, and the algorithm terminates because the sum
// a+b strictly decreases (after a subtraction we shift out at least one bit).
//
// Complexity: let L <= 33220 be the bit length (10^10000 < 2^33220).
// Parsing decimal digits is O(L^2/32), every loop iteration costs
// O(L/32) word operations, and the number of iterations is O(L), so the
// whole algorithm is O(L^2/32) word operations (about 3.5e7 in the worst
// case).  Shift amounts are always handled explicitly: a shift by 32 or more
// is first split into whole limbs, and no shift by (32 - 0) is ever formed.
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

typedef unsigned int u32;
typedef unsigned long long u64;

static const u64 BASE = 1ULL << 32;

struct Big {
    vector<u32> a;  // little-endian limbs, no leading zero limbs; empty == 0

    void trim() {
        while (!a.empty() && a.back() == 0) a.pop_back();
    }
    bool isZero() const { return a.empty(); }
    bool isEven() const { return a.empty() || (a[0] & 1u) == 0; }

    void parse(const char *s) {
        a.clear();
        int len = (int)strlen(s);
        for (int i = 0; i < len; ++i) {
            u32 carry = (u32)(s[i] - '0');
            for (size_t j = 0; j < a.size(); ++j) {
                u64 cur = (u64)a[j] * 10 + carry;
                a[j] = (u32)(cur & 0xffffffffu);
                carry = (u32)(cur >> 32);
            }
            if (carry) a.push_back(carry);
        }
        trim();
    }

    // returns -1, 0, 1
    int cmp(const Big &o) const {
        if (a.size() != o.a.size()) return a.size() < o.a.size() ? -1 : 1;
        for (size_t i = a.size(); i-- > 0;) {
            if (a[i] != o.a[i]) return a[i] < o.a[i] ? -1 : 1;
        }
        return 0;
    }

    // this -= o, requires this >= o
    void sub(const Big &o) {
        u64 borrow = 0;
        size_t n = a.size();
        for (size_t i = 0; i < n; ++i) {
            u64 rhs = (i < o.a.size() ? (u64)o.a[i] : 0ULL) + borrow;
            if ((u64)a[i] < rhs) {
                a[i] = (u32)((u64)a[i] + BASE - rhs);
                borrow = 1;
            } else {
                a[i] = (u32)((u64)a[i] - rhs);
                borrow = 0;
            }
        }
        // borrow must be 0 because this >= o
        trim();
    }

    void shr1() {
        // divide by 2: the low bit of limb i+1 becomes bit 31 of limb i,
        // so limbs are processed from low to high
        if (a.empty()) return;
        for (size_t i = 0; i + 1 < a.size(); ++i) {
            a[i] = (a[i] >> 1) | ((a[i + 1] & 1u) << 31);
        }
        a.back() >>= 1;
        trim();
    }

    void shlBits(int k) {
        if (k <= 0 || a.empty()) return;
        size_t ws = (size_t)(k >> 5);
        int bs = k & 31;
        vector<u32> r(a.size() + ws + 1, 0);
        if (bs == 0) {
            for (size_t i = 0; i < a.size(); ++i) r[i + ws] = a[i];
        } else {
            for (size_t i = 0; i < a.size(); ++i) {
                u64 v = (u64)a[i] << bs;
                r[i + ws] |= (u32)(v & 0xffffffffu);
                r[i + ws + 1] |= (u32)(v >> 32);
            }
        }
        a.swap(r);
        trim();
    }
};

char buf[20005];

int main() {
    if (scanf("%20000s", buf) != 1) return 0;
    Big A;
    A.parse(buf);
    if (scanf("%20000s", buf) != 1) return 0;
    Big B;
    B.parse(buf);

    // both inputs are guaranteed positive; still keep zero handling safe
    if (A.isZero()) {
        // print B by the same routine below
        A.a.swap(B.a);
        B.a.clear();
    }
    if (!B.isZero()) {
        int shift = 0;
        while (A.isEven() && B.isEven()) {
            A.shr1();
            B.shr1();
            ++shift;
        }
        while (A.isEven()) A.shr1();
        while (B.isEven()) B.shr1();
        while (A.cmp(B) != 0) {
            if (A.cmp(B) < 0) A.a.swap(B.a);
            A.sub(B);
            // A > B >= 1 here, so A is nonzero
            while (A.isEven()) A.shr1();
        }
        A.shlBits(shift);
    }

    // decimal output: repeatedly divide by 10^9, collect base-1e9 digits
    vector<u32> parts;
    if (A.isZero()) {
        parts.push_back(0);
    } else {
        while (!A.isZero()) {
            u64 rem = 0;
            for (size_t i = A.a.size(); i-- > 0;) {
                u64 cur = (rem << 32) | (u64)A.a[i];
                A.a[i] = (u32)(cur / 1000000000ULL);
                rem = cur % 1000000000ULL;
            }
            A.trim();
            parts.push_back((u32)rem);
        }
    }
    printf("%u", parts.back());
    for (size_t i = parts.size() - 1; i-- > 0;) printf("%09u", parts[i]);
    printf("\n");
    return 0;
}
