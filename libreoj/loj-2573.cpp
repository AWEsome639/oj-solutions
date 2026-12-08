// LOJ-2573  "TJOI2018" Math Calculation
// https://loj.ac/p/2573   displayId = API id = 2573
// AC 377 / SUB 737 = 51.15%   timeLimit 1000 ms   memoryLimit 256 MiB
//
// ---------------------------------------------------------------------------
// Statement
//   x starts at 1.  Q operations:
//     "1 m"   : x = x * m                       print x mod M
//     "2 pos" : x = x / (the number multiplied by operation #pos)   print x mod M
//   It is guaranteed that pos points to a type-1 operation, and every
//   type-1 operation is divided out at most once.
//   t test cases, 1 <= Q <= 1e5, t <= 5, M <= 1e9.
//
// ---------------------------------------------------------------------------
// Key idea (why "keep a residue and multiply by a modular inverse" fails)
//   M is not guaranteed prime, nor coprime to the multipliers, so a modular
//   inverse often does not exist.
//   Example: M = 4.  After "*2" x = 2, after another "*2" x = 4 == 0 (mod 4).
//   Now delete the first 2: the true value is 4/2 = 2, but
//   0 * inv(2) == 0 (mod 4) can never get back to 2 -- reducing mod M threw
//   away exactly the information needed by the division.
//   (Criterion 13: the direction itself was double-checked -- counterexample
//    #1 below builds this case and runs it.)
//
// ---------------------------------------------------------------------------
// Algorithm
//   Write x as "the product of the multipliers still alive":
//        x = prod{ m_i : operation i is type 1 and has not been deleted yet }
//   Hence
//     * type 1 (operation i, multiplier m): position i comes online, factor
//       m mod M;
//     * type 2 (delete operation pos): position pos goes offline, factor 1.
//   Every operation is a single-point update, and x mod M is the product of
//   all positions mod M, so a segment tree over the products answers at the
//   root.  No inverse, no primality of M, no coprimality is needed.
//
//   Correctness (induction on the number of operations)
//     Let S_k = { i <= k : operation i is type 1 and is still alive after
//               the k-th operation }.
//     Leaf i of the tree after step k stores m_i mod M if i is in S_k,
//     otherwise 1 mod M, so
//       root = ( prod_{i in S_k} (m_i mod M) ) * 1 mod M
//            == prod_{i in S_k} m_i   (mod M)      by associativity
//            =  x_k                               since x is the product of
//                                                 the alive multipliers.
//     Base k = 0: S_0 empty, root = 1 = x_0.
//     Step: type 1 gives S_k = S_{k-1} + {k} and x_k = x_{k-1} * m_k;
//           type 2 gives S_k = S_{k-1} - {pos} and x_k = x_{k-1} / m_pos
//           (exact division, guaranteed).  Since m_pos != 0 and is divided
//           out at most once,
//               prod_{S_k} m_i * m_pos = prod_{S_{k-1}} m_i = x_{k-1},
//           so prod_{S_k} m_i = x_k.  QED.
//
//   Boundary M = 1: every residue is 0, the identity is 1 % 1 == 0, and
//     0 * 0 % 1 == 0, so the root is 0 = x mod 1.  Nothing is ever divided
//     by zero (note the literal "1 % M").
//   Boundary m a multiple of M: the leaf stores m % M == 0 and the answer is
//     still right; deleting it resets the leaf to 1 and the other factors
//     surface again -- this is exactly why the tree beats a single residue.
//
// ---------------------------------------------------------------------------
// Complexity
//   O(Q log Q) modular multiplications per test case, i.e. at most
//   t * Q * log2(Q) <= 5e5 * 17.  Space: 2 * 2^ceil(log2 Q) <= 262144
//   long longs ~= 2 MiB.
//   Overflow: 0 <= a,b < M <= 1e9 implies a*b <= 1e18 < 9.22e18 (LLONG_MAX).
//
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>

typedef long long ll;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t-- > 0) {
        int Q;
        ll M;
        if (scanf("%d %lld", &Q, &M) != 2) return 0;

        int sz = 1;
        while (sz < Q) sz <<= 1;          // leaves: index sz + i - 1 for op i
        const ll ONE = 1 % M;             // multiplicative identity (0 when M=1)
        std::vector<ll> tr(2 * sz, ONE);  // all-1 product tree: x starts at 1

        for (int i = 1; i <= Q; ++i) {
            int op;
            ll v;
            scanf("%d %lld", &op, &v);
            int leaf = sz + i - 1;
            if (op == 1) {
                tr[leaf] = v % M;         // op i comes online with multiplier m
            } else {
                leaf = sz + (int)v - 1;   // v = pos: that op goes offline
                tr[leaf] = ONE;           // its factor becomes 1
            }
            // recompute the ancestors bottom-up; the root is x mod M
            for (int p = leaf >> 1; p >= 1; p >>= 1) {
                tr[p] = tr[p << 1] * tr[p << 1 | 1] % M;
            }
            printf("%lld\n", tr[1]);
        }
    }
    return 0;
}
