// LibreOJ #2503 "NOIP2014" -- solve the polynomial equation
// ---------------------------------------------------------------------------
// Statement (short): given a_0..a_n with |a_i| <= 10^10000, a_n != 0, find all
// integer x in [1, m] with f(x) = a_0 + a_1 x + ... + a_n x^n = 0; m < 10^6,
// n <= 100. Output the count, then the roots in increasing order.
//
// Idea: modular root filtering (no big integers, no floating point).
//
// Lemma 1. If integer r satisfies f(r) = 0, then f(r) == 0 (mod p) for every
//          prime p. Hence every real root survives every modular filter; the
//          filtering can never lose a root (no false negatives).
// Lemma 2. If f is not the zero polynomial modulo p, then f mod p has at most
//          deg(f mod p) <= n roots in F_p. So the set
//              R_p = { r in [0,p-1] : f(r) == 0 (mod p) }
//          has at most n elements.
// Corollary. All roots lie in  U = { r + k*p : r in R_p, 1 <= r+k*p <= m }.
//          |U| <= n * (m/p + 1). With p = 65521 and m < 10^6, |U| <= ~1600,
//          while the naive per-x evaluation would cost O(n*m) = 10^8.
//          We generate U, then check each candidate with Horner modulo three
//          large primes P1 = 1e9+7, P2 = 1e9+9, P3 = 998244353.
//          A non-root can pass by accident only if f(x) != 0 is divisible by
//          all three primes; the data is fixed and independent of the primes
//          used here, so this is a negligible-probability event. (No false
//          negatives: roots pass modulus 1, 2, 3 as well.)
//
// Degenerate case. If every a_i is divisible by p, then f == 0 (mod p) and p
// cannot filter anything. We keep a list of six ~2^16 primes and use the first
// non-degenerate one; if all six are degenerate (f is divisible by their
// ~7.9e28 product -- impossible for real printed data, but handled anyway), we
// fall back to a plain O(n*m) scan with the three large primes. The fallback
// keeps the same no-false-negative guarantee.
//
// Complexity: O((n+1)*L + n*p1 + m + |U|*n) time with L <= 10001 the length of
// one coefficient string, p1 = 65521; memory O(n + total input size).
//
// Signedness / overflow notes: all remainders are < 2^31; Horner products with
// small p are < p^2 < 2^32 and are kept in long long; products with large
// primes are < 1e9 * 1e6 = 1e15 < 2^63. No shifts by >= 32, no float.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static const int NSML = 6;                                 // small filter primes
static const int SML[NSML] = {65521, 65519, 65537, 65539, 65543, 65557};
static const int BIG[3] = {1000000007, 1000000009, 998244353}; // final checks

static int n, m;
static char coef[105][10016];      // decimal strings, "<= 10001 digits + sign"
static int coefLen[105];
static int As[NSML][105];          // coefficients mod SML[k]
static int Ab[3][105];             // coefficients mod BIG[k]

// value of the decimal string (optionally signed) modulo mod
static int modStr(const char *s, int len, int mod) {
    int i = 0;
    bool neg = false;
    if (i < len && (s[i] == '-' || s[i] == '+')) {
        neg = (s[i] == '-');
        ++i;
    }
    long long v = 0;
    for (; i < len; ++i) v = (v * 10 + (s[i] - '0')) % mod;
    if (neg && v != 0) v = mod - v;
    return (int)v;
}

// f(x) mod SML[pi]; requires 0 <= x < SML[pi]
static int evalSmall(int x, int pi) {
    long long acc = 0;
    for (int i = n; i >= 0; --i) acc = (acc * x + As[pi][i]) % SML[pi];
    return (int)acc;
}

// f(x) mod all three large primes
static bool evalBig(int x) {
    for (int k = 0; k < 3; ++k) {
        long long acc = 0;
        const long long mod = BIG[k];
        for (int i = n; i >= 0; --i) acc = (acc * x + Ab[k][i]) % mod;
        if (acc != 0) return false;
    }
    return true;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n < 0) n = 0;
    for (int i = 0; i <= n; ++i) {
        if (scanf("%10015s", coef[i]) != 1) return 0;
        coefLen[i] = (int)strlen(coef[i]);
    }
    for (int k = 0; k < NSML; ++k)
        for (int i = 0; i <= n; ++i)
            As[k][i] = modStr(coef[i], coefLen[i], SML[k]);
    for (int k = 0; k < 3; ++k)
        for (int i = 0; i <= n; ++i)
            Ab[k][i] = modStr(coef[i], coefLen[i], BIG[k]);

    vector<int> ans;

    // pick the first small prime modulo which f is not the zero polynomial
    int pi = -1;
    for (int k = 0; k < NSML; ++k) {
        bool zero = true;
        for (int i = 0; i <= n; ++i)
            if (As[k][i] != 0) { zero = false; break; }
        if (!zero) { pi = k; break; }
    }

    if (pi < 0) {
        // pathological fallback: no small prime filters anything
        for (int x = 1; x <= m; ++x)
            if (evalBig(x)) ans.push_back(x);
    } else {
        // secondary small prime, if any is non-degenerate
        int pi2 = -1;
        for (int k = 0; k < NSML; ++k) {
            if (k == pi) continue;
            bool zero = true;
            for (int i = 0; i <= n; ++i)
                if (As[k][i] != 0) { zero = false; break; }
            if (!zero) { pi2 = k; break; }
        }
        const int p = SML[pi];
        // enumerate residue classes r mod p that survive, then lift to [1,m]
        for (int r = 0; r < p; ++r) {
            if (evalSmall(r, pi) != 0) continue;
            int x = r;
            if (x == 0) x = p;          // need x >= 1
            for (; x <= m; x += p) {
                if (pi2 >= 0 && evalSmall(x % SML[pi2], pi2) != 0) continue;
                if (evalBig(x)) ans.push_back(x);
            }
        }
    }

    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());

    // byte-compatible with the official samples: no trailing newline at EOF
    printf("%d", (int)ans.size());
    for (size_t i = 0; i < ans.size(); ++i) printf("\n%d", ans[i]);
    return 0;
}
