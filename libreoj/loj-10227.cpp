// ===========================================================================
// LOJ #10227  "2^k base numeral"  (NOIP 2006 Senior, problem 4)
// https://loj.ac/p/10227
// TL 1000 ms, ML 512 MiB, checker = lines, no file IO, no subtasks.
//
// Task: count base-2^k numerals r such that
//   (1) r has at least 2 digits,
//   (2) every digit except the last is strictly smaller than its right
//       neighbour (digits strictly increase from left to right),
//   (3) the binary expansion of r has at most w bits.
// Print the count in decimal (it may exceed 64 bits; the statement promises
// at most 200 decimal digits).  Limits: 1 <= k <= 9, k < w <= 30000.
//
// ---------------------------------------------------------------------------
// Derivation (why the closed form is exact)
// ---------------------------------------------------------------------------
// Let B = 2^k (digit alphabet 0..B-1) and let the numeral have D digits
// d1 < d2 < ... < dD with d1 >= 1 (no leading zero).  The binary length is
//        (D-1)*k + bitlen(d1),        1 <= bitlen(d1) <= k.
// Put t = w / k (floor) and rem = w mod k.
//
//  * D <= t  : length <= (D-1)k + k = Dk <= tk <= w, so EVERY increasing
//    sequence of D distinct digits taken from {1,...,B-1} is legal.
//    Count = C(B-1, D)  (choose D digits; their sorted order is forced).
//
//  * D = t+1 : length = tk + bitlen(d1), hence bitlen(d1) <= rem is needed.
//    If rem = 0 this is impossible.  Otherwise d1 ranges over 1..2^rem-1 and
//    the remaining t digits are chosen from {d1+1,...,B-1}:
//        sum_{d=1}^{2^rem-1} C(B-1-d, t).
//
//  * D >= t+2: length >= (t+1)k + 1 > tk + rem = w, impossible.
//
// Answer = sum_{D=2}^{min(t,B-1)} C(B-1,D)
//        + (rem > 0 ? sum_{d=1}^{2^rem-1} C(B-1-d,t) : 0).
// Terms with t > B-1-d are zero and are skipped.
//
// Spot checks:
//   k=3,w=7  -> t=2,rem=1: C(7,2) + C(6,2) = 21+15 = 36  (official sample)
//   k=2,w=3  -> t=1,rem=1: C(2,1) = 2      (12_4, 13_4)
//   k=2,w=4  -> t=2,rem=0: C(3,2) = 3      (12_4, 13_4, 23_4)
//   k=1,w=*  -> digits 0,1 cannot form an increasing sequence of length >= 2
//               with nonzero head, answer 0.
//
// ---------------------------------------------------------------------------
// Arithmetic: decimal big integers in base 1e9 (vector<uint32_t>, low limb
// first).  Only "add", "multiply by small", "divide by small (exact)" are
// needed.  C(n,r) is produced as C(n,r-1)*(n-r+1)/r; each division is exact
// because after i steps the value is C(n-r+i, i), an integer.
// Work: O((B + 2^rem * t)) limbed operations, all tiny.
// ===========================================================================
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

static const std::uint32_t BASE = 1000000000u;

struct Big {
    std::vector<std::uint32_t> d;  // little endian, no trailing zero limbs

    Big() {}
    explicit Big(std::uint32_t v) { if (v != 0u) d.push_back(v); }

    bool isZero() const { return d.empty(); }
    void trim() { while (!d.empty() && d.back() == 0u) d.pop_back(); }

    void add(const Big &o) {
        const std::size_t n = std::max(d.size(), o.d.size());
        d.resize(n, 0u);
        std::uint32_t carry = 0u;
        for (std::size_t i = 0; i < n; ++i) {
            std::uint64_t s = static_cast<std::uint64_t>(d[i]) +
                              (i < o.d.size() ? o.d[i] : 0u) + carry;
            d[i] = static_cast<std::uint32_t>(s % BASE);
            carry = static_cast<std::uint32_t>(s / BASE);
        }
        if (carry != 0u) d.push_back(carry);
    }

    void mulSmall(std::uint32_t m) {
        if (m == 0u || d.empty()) { d.clear(); return; }
        std::uint64_t carry = 0u;
        for (std::size_t i = 0; i < d.size(); ++i) {
            std::uint64_t cur = static_cast<std::uint64_t>(d[i]) * m + carry;
            d[i] = static_cast<std::uint32_t>(cur % BASE);
            carry = cur / BASE;
        }
        while (carry != 0u) {
            d.push_back(static_cast<std::uint32_t>(carry % BASE));
            carry /= BASE;
        }
    }

    // exact division; the caller guarantees that the remainder is zero
    void divSmall(std::uint32_t m) {
        std::uint64_t rem = 0u;
        for (std::size_t i = d.size(); i-- > 0; ) {
            std::uint64_t cur = rem * BASE + d[i];
            d[i] = static_cast<std::uint32_t>(cur / m);
            rem = cur % m;
        }
        trim();
    }

    std::string str() const {
        if (d.empty()) return std::string("0");
        std::string s = std::to_string(d.back());
        char buf[16];
        for (std::size_t i = d.size() - 1; i-- > 0; ) {
            std::snprintf(buf, sizeof(buf), "%09u",
                          static_cast<unsigned>(d[i]));
            s += buf;
        }
        return s;
    }
};

// C(n, r), 0 <= r <= n <= 511; returns zero for r > n.
static Big binom(int n, int r) {
    if (r < 0 || r > n) return Big();
    Big res(1u);
    for (int i = 1; i <= r; ++i) {
        res.mulSmall(static_cast<std::uint32_t>(n - r + i));
        res.divSmall(static_cast<std::uint32_t>(i));
    }
    return res;
}

int main() {
    int k = 0, w = 0;
    if (std::scanf("%d %d", &k, &w) != 2) return 0;

    const int B = 1 << k;          // digit alphabet size, <= 512
    const int N = B - 1;           // largest digit, <= 511
    const int t = w / k;           // number of full k-bit digits
    const int rem = w % k;         // spare high bits

    Big ans;                       // 0

    // Part 1: numerals with D = 2..min(t, N) digits, all digits k bits wide.
    {
        const int lim = std::min(t, N);
        Big c(1u);                 // C(N, 0)
        for (int D = 1; D <= lim; ++D) {
            c.mulSmall(static_cast<std::uint32_t>(N - D + 1));
            c.divSmall(static_cast<std::uint32_t>(D));
            if (D >= 2) ans.add(c); // C(N, D)
        }
    }

    // Part 2: numerals with D = t+1 digits; the head uses <= rem high bits.
    if (rem > 0) {
        const int headMax = (1 << rem) - 1;
        for (int d = 1; d <= headMax; ++d) {
            const int n2 = N - d;  // digits available above the head
            if (t <= n2) ans.add(binom(n2, t));
        }
    }

    std::printf("%s\n", ans.str().c_str());
    return 0;
}
