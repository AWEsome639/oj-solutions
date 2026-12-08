// LibreOJ 10205 - Greatest Common Divisor (from "Yi Ben Tong 6.3, Example 3")
// Input : two positive integers A, B (at most 10^3000, so up to 3001 decimal
//         digits each), one per line.
// Output: gcd(A, B) on a single line.
// Limits: 1000 ms / 512 MiB, checker "lines" (exact text, no tolerance).
//
// ---------------------------------------------------------------------------
// 1. Why a big integer is unavoidable
// ---------------------------------------------------------------------------
// The bound is numeric: 10^3000 itself already needs 3001 decimal digits
// (~9969 bits).  A 64-bit integer holds at most 19 digits, so strtoll /
// unsigned long long saturates ("silently clamps") and every answer built on
// the truncated value is wrong.  double has a 53-bit mantissa, equally useless.
// So the value is stored as a little-endian vector of base-1e9 limbs:
// 3000 digits = 334 limbs, and compare/subtract/halve/double each cost O(limbs).
//
// 2. Algorithm: Stein's binary GCD (only subtraction and halving)
// ---------------------------------------------------------------------------
// For positive integers:
//   (1) gcd(a, a)   = a
//   (2) gcd(2a,2b)  = 2 * gcd(a, b)
//   (3) gcd(2a, b)  = gcd(a, b)            (b odd)
//   (4) gcd(a, b)   = gcd(a - b, b)        (a > b, both odd)
//
// Proof.  (1) is the definition.  For (3): let p be an odd prime; p | 2a <=>
// p | a, while p | b is unaffected by the factor 2, and 2 itself cannot divide
// the odd b -- hence the multiset of common primes is unchanged.  For (2) the
// same argument applies to the odd primes and both arguments contribute one
// factor 2, so the exponent of 2 in the gcd grows by exactly one.  For (4):
// d | a and d | b => d | (a-b); conversely d | (a-b) and d | b => d | a.
// The sets of common divisors are equal, so their maxima (the gcd) are equal.
//
// Execution: (a) strip the common factor 2 into the counter k by (2);
// (b) remove the remaining factors 2 from each argument by (3), so both are
// odd; (c) while the values differ, subtract the smaller from the larger (4)
// and strip the factor 2 that the difference of two odd numbers must carry
// (3); (d) the surviving value is the odd part of the gcd, and multiplying it
// by 2^k (2) yields the answer.
//
// Termination / complexity: every round of (c) strictly decreases a+b and
// removes at least one bit of the total bit length, so there are O(bits) rounds
// (<= about 20000 here), each O(334) limb operations with 64-bit intermediates.
// Worst case ~1e7 primitive operations: comfortably below the 1 s limit.
//
// 3. Portability notes
// ---------------------------------------------------------------------------
// * Judge rule 10: `x >> b` with b >= 32 on a 32-bit type is UB, so no
//   variable shift is used anywhere; halving/doubling are done limb-wise on
//   9-digit chunks with 64-bit intermediates (no 32-bit overflow either:
//   a limb < 1e9, doubling plus carry < 2e9+1, and rem*1e9+limb < 1e18 < 2^63).
// * Judge rule 17: this file is pure ASCII and includes <cstdio>/<string>/
//   <vector> only -- no <cmath>, no locale, no digit separators.
// * Judge rule 379 is not applicable: no modular inverse, no modulus at all.
// * Input may end lines with "\r\n"; tokens are read digit-run by digit-run,
//   so a stray '\r' is skipped instead of being parsed as part of a number.
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

namespace {

const unsigned int BASE = 1000000000u;  // 1e9 per limb
typedef std::vector<unsigned int> Big;  // little-endian, each limb in [0, 1e9)

// Drop high zero limbs.  The empty vector denotes 0.
void trim(Big &a) {
    while (!a.empty() && a.back() == 0u) a.pop_back();
}

bool even(const Big &a) { return a.empty() || ((a[0] & 1u) == 0u); }

Big fromDecimal(const std::string &s) {
    Big a;
    const int n = static_cast<int>(s.size());
    for (int hi = n; hi > 0; hi -= 9) {
        const int lo = std::max(0, hi - 9);
        unsigned int v = 0u;
        for (int i = lo; i < hi; ++i) v = v * 10u + static_cast<unsigned int>(s[i] - '0');
        a.push_back(v);
    }
    trim(a);
    return a;
}

// -1 if a < b, 0 if equal, +1 if a > b.
int compare(const Big &a, const Big &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

// a -= b, requires a >= b.
void subtractFrom(Big &a, const Big &b) {
    long long borrow = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        long long cur = static_cast<long long>(a[i]) - borrow;
        if (i < b.size()) cur -= static_cast<long long>(b[i]);
        if (cur < 0) {
            cur += static_cast<long long>(BASE);
            borrow = 1;
        } else {
            borrow = 0;
        }
        a[i] = static_cast<unsigned int>(cur);
    }
    trim(a);
}

// a /= 2, requires a even (a may be 0).
void halve(Big &a) {
    unsigned long long rem = 0;
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
        unsigned long long cur = rem * BASE + a[i];
        a[i] = static_cast<unsigned int>(cur / 2);
        rem = cur & 1ULL;
    }
    trim(a);
}

// a *= 2.
void doubleIt(Big &a) {
    if (a.empty()) return;
    unsigned long long carry = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        unsigned long long cur = static_cast<unsigned long long>(a[i]) * 2ULL + carry;
        a[i] = static_cast<unsigned int>(cur % BASE);
        carry = cur / BASE;
    }
    if (carry != 0) a.push_back(static_cast<unsigned int>(carry));
}

std::string toDecimal(const Big &a) {
    if (a.empty()) return std::string("0");
    std::string s = std::to_string(a.back());
    for (int i = static_cast<int>(a.size()) - 2; i >= 0; --i) {
        std::string t = std::to_string(a[i]);
        s += std::string(9 - t.size(), '0');
        s += t;
    }
    return s;
}

// Reads the next run of decimal digits.  Returns false at end of input.
bool readToken(std::string &s) {
    s.clear();
    int c;
    do {
        c = std::getchar();
    } while (c != EOF && !(c >= '0' && c <= '9'));
    if (c == EOF) return false;
    while (c != EOF && c >= '0' && c <= '9') {
        s.push_back(static_cast<char>(c));
        c = std::getchar();
    }
    return true;
}

}  // namespace

int main() {
    std::string sa, sb;
    if (!readToken(sa)) return 0;
    if (!readToken(sb)) sb = "0";  // defensive: gcd(A, 0) = A

    Big a = fromDecimal(sa);
    Big b = fromDecimal(sb);
    if (a.empty()) {  // gcd(0, b) = b
        std::string out = toDecimal(b);
        out.push_back('\n');
        std::fputs(out.c_str(), stdout);
        return 0;
    }
    if (b.empty()) {
        std::string out = toDecimal(a);
        out.push_back('\n');
        std::fputs(out.c_str(), stdout);
        return 0;
    }

    // (a) common factor 2 -> k
    int k = 0;
    while (even(a) && even(b)) {
        halve(a);
        halve(b);
        ++k;
    }
    // (b) make both odd
    while (even(a)) halve(a);
    while (even(b)) halve(b);
    // (c) subtract / strip 2 while they differ
    while (true) {
        int c = compare(a, b);
        if (c == 0) break;
        if (c > 0) {
            subtractFrom(a, b);
            while (even(a)) halve(a);
        } else {
            subtractFrom(b, a);
            while (even(b)) halve(b);
        }
    }
    // (d) odd part * 2^k
    for (int i = 0; i < k; ++i) doubleIt(a);

    std::string out = toDecimal(a);
    out.push_back('\n');
    std::fputs(out.c_str(), stdout);
    return 0;
}
