// LOJ #6615  "THUPC 2019" divide / divide (GeGe's Division)
//
// Statement (zh -> condensed): choose n pairwise distinct points on a circle,
// draw the segment between every pair of them.  The cake (disk) is cut into
// pieces.  Print, for every query n (0 <= n <= 64, at most 20 lines), the
// MAXIMUM possible number of pieces.
//
// ---------------------------------------------------------------------------
// Answer:  pieces = 1 + C(n,2) + C(n,4)
// ---------------------------------------------------------------------------
//
// Derivation (planar graph + Euler).
//   Let the n boundary points and the I interior chord crossings be the
//   vertices, V = n + I.  Every chord that carries k interior vertices is
//   split into k+1 edges; summing over the C(n,2) chords gives
//   sum_c (k_c + 1) = (sum_c k_c) + C(n,2).  Each interior vertex lies on
//   exactly two chords when no three chords are concurrent, so
//   sum_c k_c = 2I.  Adding the n arcs of the circle:
//       E = 2I + C(n,2) + n.
//   Euler (the drawing is connected):  V - E + F = 2, hence
//       F = 2 - (n + I) + (2I + C(n,2) + n) = 2 + I + C(n,2).
//   F counts the outer face too, so the number of pieces of cake is
//       pieces = F - 1 = 1 + C(n,2) + I.                       (1)
//   If several chords pass through one interior vertex (say d chords, d >= 2),
//   then summing k_c over chords counts that vertex d times, so the general
//   form of (1) is
//       pieces = 1 + C(n,2) + sum over interior vertices (d_v - 1).      (2)
//   (Derivation: E = sum_c (k_c+1) + n = (sum_v d_v) + C(n,2) + n and
//    F = 2 - (n + V_int) + E lead to the same conclusion.)
//
// Maximality: every interior crossing is determined by the 4 endpoints of the
// two crossing chords.  In cyclic order a,b,c,d the two chords must be (a,c)
// and (b,d); the pairings (a,b),(c,d) and (a,d),(b,c) do not cross inside the
// disk.  Hence a 4-element subset yields at most one crossing pair, and
//   sum over vertices C(d_v,2) <= C(n,4)   (each crossing pair uses 4 points).
// Since d_v - 1 <= C(d_v,2) for every d_v >= 2, formula (2) gives
//   pieces <= 1 + C(n,2) + C(n,4),
// with equality exactly when all d_v = 2 and all C(n,4) subsets produce a
// crossing.  A generic placement (points at algebraically independent angles)
// satisfies this: the bad placements -- three chords concurrent, or two
// crossings coinciding -- form a finite union of algebraic conditions, so
// I = C(n,4) is attained.  Therefore max pieces = 1 + C(n,2) + C(n,4).
//   A regular polygon is NOT maximal: the regular hexagon has its three long
//   diagonals concurrent in the centre, so there are 13 instead of 15 interior
//   vertices (12 ordinary + one with d = 3, giving sum(d_v - 1) = 14 < 15)
//   and only 30 pieces, not 31 -- this is exactly why generic position is
//   needed.  (The regular octagon gives 88 < 99, the regular 10-gon 230 < 256.)
//   The bound is verified independently by constructing the real arrangement
//   of chords and counting faces via Euler (work/easy/loj6615_geom.py).
//
// Sanity endpoints (cf. official std of THUPC2019):
//   n=0 -> 1, n=1 -> 1, n=2 -> 2, n=3 -> 4, n=4 -> 8, n=5 -> 16, n=64 -> 637393.
//   For n in {0,1,2,3} the product n(n-1)(n-2)(n-3) contains a zero factor, so
//   the same expression already returns C(n,4) = 0 -- no special case, no clamp.
//
// Complexity: O(1) per query, O(1) memory.  Values: C(64,4) = 635376, the
// answer fits easily in 64-bit (and even in 32-bit; long long is used so that
// the intermediate product never needs a range argument).
//
// No shifts, no modular arithmetic, no division by a possibly non-invertible
// modulus, no floating point, no silent clamping.

#include <cstdio>

int main() {
    long long n;
    while (std::scanf("%lld", &n) == 1) {
        long long c2 = n * (n - 1) / 2;
        long long c4 = n * (n - 1) * (n - 2) * (n - 3) / 24;
        std::printf("%lld\n", 1 + c2 + c4);
    }
    return 0;
}
