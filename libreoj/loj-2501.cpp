// LibreOJ 2501 -- "NOIP2014" Wireless Network Transmitter Site Selection
// displayId 2501, API id 2501.  AC 291/594 = 48.99% (2026-12-05).
//
// Statement (exact).  129 north-south streets X = 0..128 and 129 east-west
// streets Y = 0..128 form a unit grid; a junction is (X,Y).  At most 20
// junctions hold k > 0 public places (same junction never listed twice).
// One transmitter with parameter d is installed at some junction and covers
// the closed square of side 2d centered there, so junction (x,y) is covered
// by an installation at (X,Y) iff |X-x| <= d and |Y-y| <= d.
// Output, in this order and separated by one space: the number of junctions
// reaching the maximum covered place count, then that maximum count.
//
// Idea.  For one point (x,y) the set of centers that cover it is a rectangle
// of the center grid:
//     X in [x-d, x+d] clipped to [0,128],
//     Y in [y-d, y+d] clipped to [0,128].
// Add k on that rectangle with a 2D difference array, do one prefix-sum
// sweep, then read every junction: take the maximum and count the ties.
//
// Why the clipping is exact (it clamps the *domain*, never the answer).
// [x-d, x+d] intersect [0,128] = [max(0,x-d), min(128,x+d)]; since
// 0 <= x <= 128 the interval is non-empty (it contains x).  A center may only
// sit on a junction, so restricting each rectangle to [0,128]^2 changes no
// queried cell and drops no candidate.  No other truncation happens, and the
// output is never adjusted.
//
// Why the computed value is the true covered sum.  Let Rect(p) be the
// rectangle of p before clipping and C(p) after clipping.  The difference
// array plus the prefix sum returns
//     V(c) = sum over points p of k(p) * [c is in C(p)]
// for every c in [0,128]^2 (standard 2D difference identity).  Clipping only
// deletes cells outside the center grid, hence for c in [0,128]^2
//     c in C(p)  <=>  c in Rect(p)
//                <=>  |c.X - x(p)| <= d and |c.Y - y(p)| <= d
//                <=>  an installation at c covers p    (by the square's
//                                                    definition, border
//                                                    included).
// So V(c) is exactly the number of public places covered from c.  Taking the
// maximum over the 129*129 junctions therefore yields the true optimum, and
// counting the junctions equal to it yields the true scheme count.  Both
// outputs are computed by the same sweep, so the printed order (schemes
// first, then the maximum) matches the statement.
//
// Complexity: O(129*129 + n) time, O(129*129) memory.  Bounds: n <= 20,
// k <= 10^6, so every sum is at most 2*10^7 and fits even in int; long long
// is used with a wide margin.  No bit shifts, no floating point, no cmath
// functions, ASCII only.

#include <cstdio>
#include <cstring>
#include <algorithm>

namespace {
const int MAXP = 128;          // junction coordinates are 0..128
const int GRID = MAXP + 1;     // 129 junctions on each axis
const int DIM  = GRID + 2;     // +2: the corner index MAXP+1 must be writable
long long dif[DIM][DIM];
}  // namespace

int main() {
    int d = 0, n = 0;
    if (std::scanf("%d", &d) != 1) return 0;
    if (std::scanf("%d", &n) != 1) return 0;
    std::memset(dif, 0, sizeof(dif));

    for (int i = 0; i < n; ++i) {
        int x = 0, y = 0, k = 0;
        if (std::scanf("%d %d %d", &x, &y, &k) != 3) return 0;
        // Centers whose square covers (x,y): one exact closed rectangle.
        const int x1 = std::max(0, x - d);
        const int x2 = std::min(MAXP, x + d);
        const int y1 = std::max(0, y - d);
        const int y2 = std::min(MAXP, y + d);
        dif[x1][y1] += k;
        dif[x1][y2 + 1] -= k;
        dif[x2 + 1][y1] -= k;
        dif[x2 + 1][y2 + 1] += k;
    }

    long long best = -1;   // maximum covered sum seen so far
    long long ways = 0;    // how many junctions reach it
    for (int X = 0; X < GRID; ++X) {
        for (int Y = 0; Y < GRID; ++Y) {
            // In-place 2D prefix sum; the three neighbours are already final
            // because X and Y grow.
            if (X > 0) dif[X][Y] += dif[X - 1][Y];
            if (Y > 0) dif[X][Y] += dif[X][Y - 1];
            if (X > 0 && Y > 0) dif[X][Y] -= dif[X - 1][Y - 1];
            const long long v = dif[X][Y];
            if (v > best) {
                best = v;
                ways = 1;
            } else if (v == best) {
                ++ways;
            }
        }
    }

    std::printf("%lld %lld\n", ways, best);
    return 0;
}
