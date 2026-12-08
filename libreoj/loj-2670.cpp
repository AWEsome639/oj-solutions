// LOJ 2670  "NOI2012" Random Number Generator
// ---------------------------------------------------------------------------
// Statement: given m, a, c, X0, n, g, generate
//     X_{k+1} = (a * X_k + c) mod m        (k >= 0)
// and print X_n mod g.
// Limits: n <= 1e18, m,a,c,X0 <= 1e18, 1 <= g <= 1e8, m >= 1.
//
// 1. Matrix form.
//    Let B = [[a, c], [0, 1]]  (taken mod m) and v_k = [X_k; 1].
//    Then v_{k+1} = B * v_k (mod m), so by induction v_n = B^n * v_0:
//      - n = 0: B^0 v_0 = v_0.
//      - step: B^{k+1} v_0 = B (B^k v_0) = B v_k = v_{k+1}.
//    Therefore X_n = (B^n)[0][0] * X_0 + (B^n)[0][1]  (mod m).
//
// 2. Exponentiation by repeated squaring: at most 60 squarings for n <= 1e18,
//    i.e. O(log n) time and O(1) memory.
//
// 3. Why 128-bit multiplication is mandatory.
//    m can be 1e18, so a matrix entry is < 1e18 and a single product reaches
//    ~1e36, while 64-bit unsigned wraps at 2^64 ~ 1.8e19.  A 64-bit product
//    silently returns a wrong residue: subtasks 18-20 (m,a,c,X0 <= 1e18) are
//    exactly the ones that punish it.  unsigned __int128 holds 3.4e38, and
//    the sum of the two products is < 2e36, so nothing overflows.
//
// 4. Why no modular inverse is used.
//    The closed form X_n = a^n X_0 + c * (a^n - 1) / (a - 1) needs the inverse
//    of a - 1 mod m, which exists only if gcd(a - 1, m) = 1.  Here m is not
//    guaranteed prime and gcd(m, a - 1) = 1 holds only on subtasks 5-7, 13-14
//    and 19, so an inverse-based solution would divide by a non-invertible
//    value on the other subtasks.  Matrix power uses no division at all.
//
// 5. Input reduction is exact, not a clamp.
//    X_{k+1} depends on X_k only through (a * X_k + c) mod m, so replacing
//    a, c, X0 by their residues mod m changes no X_k for k >= 1 (n >= 1 is
//    guaranteed, so X_0 itself is never printed).  Every product is reduced
//    mod m again inside mul(), so no value is silently truncated anywhere.
//
// Complexity: O(log n) time, O(1) extra memory.
//
// Subtask coverage (the statement lists 20 independent test points):
//   1-4    n <= 1e4,  all <= 1e4,  m prime       -> same code, trivial
//   5-7    n <= 1e5,  all <= 1e4,  gcd(m,a-1)=1  -> same code
//   8      n <= 1e6,  all <= 1e4                 -> same code
//   9-10   n <= 1e6,  all <= 1e9                 -> same code
//   11-12  n <= 1e12, all <= 1e9,  m prime       -> O(log n) required
//   13-14  n <= 1e16, all <= 1e9,  gcd(m,a-1)=1  -> O(log n) required
//   15-17  n <= 1e18, all <= 1e9                 -> logs n, 128-bit safe
//   18     n <= 1e18, all <= 1e18, m prime       -> __int128 mandatory
//   19     n <= 1e18, all <= 1e18, gcd(m,a-1)=1  -> __int128 mandatory
//   20     n <= 1e18, all <= 1e18                -> __int128 mandatory
//   One code path covers all 20; there is no special case per subtask.
//
// Closed-form endpoints used as independent oracles in the tests:
//   a = 1 (mod m): X_n = (X_0 + n*c) mod m
//   a = 0 (mod m): X_n = c mod m for every n >= 1
//   c = 0 (mod m): X_n = a^n * X_0 mod m
//   m = 1        : X_n = 0
// ---------------------------------------------------------------------------
#include <cstdio>

typedef unsigned long long u64;
typedef unsigned __int128 u128;

static u64 MOD;  // m, the modulus of the recurrence

struct Mat {
    u64 v[2][2];
};

// C = A * B mod MOD.  Each product is < 1e36, their sum < 2e36 < 2^128, so
// the u128 accumulator is exact and the reduction is a true modulo, not a
// clamp.
static Mat mul(const Mat &A, const Mat &B) {
    Mat C;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            u128 s = 0;
            for (int k = 0; k < 2; k++) s += (u128)A.v[i][k] * (u128)B.v[k][j];
            C.v[i][j] = (u64)(s % MOD);
        }
    }
    return C;
}

int main() {
    u64 m, a, c, x0, n, g;
    if (scanf("%llu %llu %llu %llu %llu %llu", &m, &a, &c, &x0, &n, &g) != 6)
        return 0;
    MOD = m;
    a %= m;
    c %= m;
    x0 %= m;

    // R = identity, B = generator matrix; bit scan of n from low to high.
    u64 one = 1 % m;  // m == 1 gives the all-zero matrix, which is correct
    Mat R = {{{one, 0}, {0, one}}};
    Mat B = {{{a, c}, {0, one}}};
    u64 e = n;
    while (e != 0) {
        if (e & 1) R = mul(R, B);
        B = mul(B, B);
        e >>= 1;  // e is u64, so shifting by at most 63 bits is defined
    }

    // X_n = row 0 of R applied to [X_0; 1], reduced mod m (< 1e18, fits u64).
    u64 xn = (u64)(((u128)R.v[0][0] * x0 + R.v[0][1]) % (u128)m);
    printf("%llu\n", xn % g);
    return 0;
}
