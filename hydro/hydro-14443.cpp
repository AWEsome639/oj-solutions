// Hydro pid 14443 = luogu P10499 "Switch Problem" (Kai Guan Wen Ti).
//
// Statement in one line: there are N switches; operating switch i toggles i
// itself and every switch j listed for the pair (i, j); every switch may be
// operated at most once; count the number of operation sets that turn the
// given start configuration into the given target configuration.
//
// ---------------------------------------------------------------------------
// Derivation.
//
// Represent a configuration (and a set of operated switches) as a bit vector
// over GF(2): bit i is the state of switch i / whether switch i is operated.
// Let x be the 0/1 vector of operated switches.  Operating i adds (mod 2) the
// fixed pattern eff[i], where
//
//      eff[i] = (1 << i) | { 1 << j : pair (i, j) appears in the input }.
//
// The self bit is always present: a switch always changes its own state.
// XOR-ing the patterns of all chosen switches gives the total state change, so
// the requirement is
//
//      XOR_{i in S} eff[i] = start XOR target =: b.                  (1)
//
// The left side is a linear combination of the N vectors eff[0..N-1] over
// GF(2), hence (1) is solvable iff b lies in the span of those vectors.  If it
// does, the solution set is an affine subspace of dimension N - rank, so there
// are exactly 2^(N - rank) operation sets (each switch is used 0 or 1 time, so
// a set and its indicator vector are the same object; order is irrelevant).
//
// Gaussian elimination on 64-bit masks: for every vector keep one pivot per
// highest set bit.  Inserting eff[i] gives the rank; then reduce b by the same
// pivots.  b reduces to zero iff it is in the span.
//
// Complexity: O(K * N^2) bit operations, i.e. O(K * N * 64) word operations.
// With N < 29 and K <= 10 this is at most a few thousand word operations.
// Memory: O(N) machine words.
//
// ---------------------------------------------------------------------------
// Notes on the input format (the part that is easy to get wrong).
//
//  * K test groups, one output line per group -- exactly K lines are printed.
//  * Inside a group: N, then N start bits, then N target bits, then pairs
//    "i j" (1-based) until the pair "0 0".  The "0 0" belongs to the group.
//  * A pair may repeat or be a self pair; OR-ing the bits makes the effect
//    idempotent, which matches "the switch changes state" semantics.
//  * When the system is inconsistent the exact required line is
//        Oh,it's impossible~!!
//    (no space after the comma, two exclamation marks).
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>

typedef unsigned long long u64;

static const int MAXN = 63;      // statement guarantees N < 29

static u64 eff[MAXN];            // effect mask of each switch
static u64 basis[64];            // basis[b] has highest set bit b, if nonzero

int main() {
    int K;
    if (scanf("%d", &K) != 1) return 0;

    while (K-- > 0) {
        int N;
        if (scanf("%d", &N) != 1) return 0;

        // Every switch always toggles itself.
        for (int i = 0; i < N; ++i) eff[i] = 1ULL << i;

        // b = start XOR target, built directly from the two bit lists.
        u64 b = 0;
        for (int i = 0; i < N; ++i) {
            int v;
            if (scanf("%d", &v) != 1) return 0;
            if (v & 1) b ^= 1ULL << i;
        }
        for (int i = 0; i < N; ++i) {
            int v;
            if (scanf("%d", &v) != 1) return 0;
            if (v & 1) b ^= 1ULL << i;
        }

        // Relations: operating a toggles b as well.
        int a, c;
        while (scanf("%d %d", &a, &c) == 2 && (a != 0 || c != 0)) {
            --a;
            --c;
            eff[a] |= 1ULL << c;
        }

        // Build the linear basis of the effect vectors.
        memset(basis, 0, sizeof(basis));
        int rank = 0;
        for (int i = 0; i < N; ++i) {
            u64 x = eff[i];
            for (int bit = N - 1; bit >= 0; --bit) {
                if (((x >> bit) & 1ULL) == 0) continue;
                if (basis[bit] == 0) {
                    basis[bit] = x;
                    ++rank;
                    x = 0;
                    break;
                }
                x ^= basis[bit];
            }
        }

        // Reduce b with the same pivots; b == 0 iff it is in the span.
        u64 t = b;
        for (int bit = N - 1; bit >= 0; --bit) {
            if (((t >> bit) & 1ULL) == 0) continue;
            if (basis[bit] == 0) {
                t = 1;               // an unremovable bit: no solution
                break;
            }
            t ^= basis[bit];
        }

        if (t != 0) {
            printf("Oh,it's impossible~!!\n");
        } else {
            // Free variables = N - rank; N < 29 so this fits comfortably.
            printf("%lld\n", 1LL << (N - rank));
        }
    }
    return 0;
}
