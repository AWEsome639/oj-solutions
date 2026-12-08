// LOJ 10238 - Grid (original: BZOJ 3907)
// Count monotone lattice paths from (0,0) to (n,m) using steps R=(+1,0) and
// U=(0,+1), with n >= m, such that EVERY visited point (x,y) satisfies x >= y.
//
// DERIVATION (reflection principle), answer = C(n+m,m) - C(n+m,m-1):
//   Let N = n+m.  Every monotone path has exactly N steps, of which m are U,
//   so the total number of unrestricted paths is C(N,m).
//   Call a path bad if some visited point has y = x+1.  (A path that violates
//   x >= y must hit y = x+1, because each step changes y-x by +1 or -1.)
//   For a bad path, let P be the FIRST point with y = x+1.  Reflect the prefix
//   (0,0)->P across the line y = x+1.  The reflected prefix starts at (-1,1)
//   and ends at P, and the suffix P->(n,m) is unchanged.  Because P is the
//   first contact, the prefix before P lies strictly below y = x+1, so its
//   reflection lies strictly above the line and the concatenation is an
//   ARBITRARY monotone path from (-1,1) to (n,m).  Conversely, reflecting the
//   prefix of any such path up to its last contact with y = x+1 gives a bad
//   path.  Hence bad paths <-> monotone paths (-1,1)->(n,m), and the count is
//   C((n+1)+(m-1), m-1) = C(N, m-1).
//   Therefore answer = C(N,m) - C(N,m-1).
//   Non-negativity: m <= n implies m <= N/2, and C(N,k) is non-decreasing for
//   k <= N/2, so C(N,m) >= C(N,m-1).  (For m = n the answer is Catalan(n).)
//   Endpoint sanity: m = 1 gives C(n+1,1) - C(n+1,0) = n, which matches the
//   direct count (the first step must be R, then one U among n positions).
//
// BIG INTEGER: base 1e9, little-endian vector<uint32_t>, no leading zero limbs.
//   C(N,k) is built as v = 1; for i = 1..k: v *= (N-k+i); v /= i.
//   Every division is exact: C(N-k+i-1,i-1) * (N-k+i) / i = C(N-k+i,i).
//   Products fit in uint64: digit < 1e9, multiplier <= 1e4, carry < 1e9.
//   Long division: rem < i <= 1e4, cur = rem*1e9 + digit < 1.0001e13.
//
// Complexity: O(m * D) word operations where D <= 335 limbs (C(10000,5000) has
//   3009 digits); memory O(D).  Input is a single line "n m".
//
// NOTE: this file is pure ASCII on purpose (submission requirement).

#include <cstdio>
#include <cstdint>
#include <vector>
using namespace std;

static const uint32_t BASE = 1000000000u;

struct Big {
    vector<uint32_t> d;  // little-endian limbs, no leading zeros; empty == 0

    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
    }

    void mulSmall(uint32_t m) {
        if (m == 0 || d.empty()) { d.clear(); return; }
        uint64_t carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            uint64_t cur = (uint64_t)d[i] * (uint64_t)m + carry;
            d[i] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) {
            d.push_back((uint32_t)(carry % BASE));
            carry /= BASE;
        }
    }

    void divSmall(uint32_t m) {  // exact division, m >= 1
        uint64_t rem = 0;
        for (size_t i = d.size(); i-- > 0; ) {
            uint64_t cur = rem * (uint64_t)BASE + (uint64_t)d[i];
            d[i] = (uint32_t)(cur / m);
            rem = cur % m;
        }
        trim();
    }

    void sub(const Big &o) {  // *this -= o, requires *this >= o
        int64_t borrow = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            int64_t cur = (int64_t)d[i] - borrow -
                          (i < o.d.size() ? (int64_t)o.d[i] : 0);
            if (cur < 0) { cur += (int64_t)BASE; borrow = 1; }
            else borrow = 0;
            d[i] = (uint32_t)cur;
        }
        trim();
    }

    void print() const {
        if (d.empty()) { printf("0\n"); return; }
        printf("%u", d.back());
        for (size_t i = d.size() - 1; i-- > 0; ) printf("%09u", d[i]);
        printf("\n");
    }
};

static Big comb(int N, int k) {
    if (k < 0 || k > N) return Big();       // 0
    if (k > N - k) k = N - k;               // symmetry, keeps loop short
    Big v;
    v.d.push_back(1);
    for (int i = 1; i <= k; ++i) {
        v.mulSmall((uint32_t)(N - k + i));
        v.divSmall((uint32_t)i);
    }
    return v;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    Big total = comb(n + m, m);
    Big bad   = comb(n + m, m - 1);
    total.sub(bad);
    total.print();
    return 0;
}
