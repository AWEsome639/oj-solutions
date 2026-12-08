// LOJ #6185  "Alkyl Counting"  (alkyl radicals C(n)H(2n+1))
// Count n-carbon alkyl radicals C(n)H(2n+1), i.e. rooted trees with n nodes
// in which every node has at most 3 children, modulo 1e9+7.  n <= 400.
//
// MODEL
// Root the tree at the distinguished vertex (the radical centre).  A non-root
// vertex has exactly one parent, so degree <= 4 means at most 3 children; the
// root has no parent, so degree <= 3 also means at most 3 children.  Hence we
// count unordered rooted trees where each node has 0..3 children, and children
// are unordered (stereoisomers are ignored), which is exactly OEIS A000598.
//
// RECURRENCE
// Let a[n] = number of such trees with n nodes, a[0] = 0.
// A tree with n nodes = root + a multiset of at most 3 child subtrees whose
// sizes sum to n-1.  Let m_k(m) = number of multisets of exactly k trees with
// total size m.  Then
//        a[n] = m_0(n-1) + m_1(n-1) + m_2(n-1) + m_3(n-1),
// with m_0(0) = 1 and m_0(m) = 0 for m > 0, m_1(m) = a[m].
//
// Multisets are counted by Burnside's lemma.  Write A(x) = sum_i a[i] x^i,
// let A2 = A*A and A3 = A*A*A be ordinary (ordered) convolutions, and let
// B = A(x)*A(x^2), C = A(x^3) (i.e. B[m] = sum_{p} a[p]*a[(m-p)/2] over even
// m-p, C[m] = a[m/3] when 3 | m).
//
// k = 2.  Group S_2 = {identity, swap}.  Multisets fixed by the swap are the
//        ones made of two equal trees, whose generating function is A(x^2):
//            2*m_2(m) = A2[m] + A(x^2)[m].
//
// k = 3.  Group S_3 has one identity, three transpositions, two 3-cycles.
//        A multiset fixed by a transposition is one 1-set plus one 2-set,
//        gf A(x)A(x^2) = B; fixed by a 3-cycle it is three equal trees,
//        gf A(x^3) = C.  Hence
//            6*m_3(m) = A3[m] + 3*B[m] + 2*C[m].
//
// The modulus 1e9+7 is prime, so 2 and 6 are invertible (INV2, INV6 below);
// no inverse of a non-unit is ever needed.
//
// EVALUATION ORDER / COMPLEXITY
// a[n] needs m_*(n-1), which only involves a[1..n-1], so we sweep n upwards.
// At step n (m = n-1) we evaluate A2[m] and B[m] in O(m), C[m] in O(1), and
// A3[m] = sum_p a[p]*A2[m-p] in O(m) using already computed A2.  Total
// O(n^2) time, O(n) memory; for n = 400 this is ~1e5 operations.
//
// PARITY / OVERFLOW NOTES
// All products are of two values < 1e9+7, so they fit in signed 64-bit; every
// sum is reduced modulo 1e9+7 immediately.  The only shift is (q >> 1) with
// q <= n, so there is no shift-count UB anywhere.  No integer division is
// performed except multiplication by INV2 / INV6 modulo a prime.
//
// NO SILENT CLAMPING: storage is sized from the input n itself, so there is no
// "if (n > TABLE) n = TABLE" fudge; an out-of-range input would be rejected by
// the allocator instead of silently answering a different question.

#include <cstdio>
#include <vector>

typedef long long ll;
typedef std::vector<ll> vec;

static const ll MOD = 1000000007LL;
static const ll INV2 = 500000004LL;    /* inverse of 2 modulo 1e9+7 */
static const ll INV6 = 166666668LL;    /* inverse of 6 modulo 1e9+7 */

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { printf("0\n"); return 0; }

    vec a(n + 2, 0);    /* a[i] = number of rooted trees with i nodes */
    vec A2(n + 2, 0);   /* A2[q] = sum_p a[p]*a[q-p] (ordered pairs) */
    vec Bx(n + 2, 0);   /* Bx[q] = sum_p a[p]*a[(q-p)/2] over even q-p */
    vec Cx(n + 2, 0);   /* Cx[q] = a[q/3] when 3 | q, else 0 */

    a[1] = 1;                      /* one node: the empty tree on the root */

    for (int i = 2; i <= n; ++i) {
        int m = i - 1;             /* total size available for children */

        /* ordered pairs summing to m */
        ll s2 = 0;
        for (int p = 1; p < m; ++p)
            s2 = (s2 + a[p] * a[m - p]) % MOD;
        A2[m] = s2;

        /* A(x)*A(x^2) coefficient at m */
        ll sb = 0;
        for (int p = 1; p < m; ++p) {
            int q = m - p;
            if ((q & 1) == 0) sb = (sb + a[p] * a[q >> 1]) % MOD;
        }
        Bx[m] = sb;

        /* A(x^3) coefficient at m */
        Cx[m] = (m % 3 == 0) ? a[m / 3] : 0;

        /* ordered triples summing to m, via A2 (already known for < m) */
        ll s3 = 0;
        for (int p = 1; p < m; ++p)
            s3 = (s3 + a[p] * A2[m - p]) % MOD;

        /* Burnside: multisets of exactly 2 and exactly 3 trees */
        ll m2 = (s2 + ((m & 1) == 0 ? a[m >> 1] : 0)) % MOD * INV2 % MOD;
        ll m3 = (s3 + 3 * sb % MOD + 2 * Cx[m] % MOD) % MOD * INV6 % MOD;

        /* multiset of exactly 1 tree; the k = 0 case (empty multiset) can only
           occur for m = 0, i.e. n = 1, which is seeded as a[1] = 1 above */
        a[i] = (a[m] + m2 + m3) % MOD;
    }

    printf("%lld\n", a[n] % MOD);
    return 0;
}
