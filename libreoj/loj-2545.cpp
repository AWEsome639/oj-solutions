// LOJ 2545 / JXOI2018 "Guards"  (displayId = api id = 2545)
//
// Story: n pavilions at (i, h[i]); a guard at q watches every visible
// pavilion p with p <= q.  p is visible from q iff every intermediate
// pavilion k (p < k < q) lies strictly below the segment p-q (if the
// segment touches/enters the mountain the view is blocked).  For each
// interval [l, r] we need the minimum number of guards (placed only at
// pavilions of [l, r]) covering every pavilion of [l, r]; output the
// xor of all answers.
//
// Key facts (all with exact integer comparisons, no floating point):
//   1) The rightmost pavilion r can only be watched by a guard at r,
//      so every interval [l, r] uses a guard at r.
//   2) Guard r sees exactly the positions l whose slope
//      (h[r]-h[l])/(r-l) is a strict minimum among the slopes of
//      l+1..r-1 ("upper hull" seen from r).
//   3) The positions not seen from r split into maximal blocks
//      [a, b] between two consecutive visible positions L = a-1 and
//      R = b+1.  Every pavilion of such a block is strictly below the
//      line L-R, while every point x in (R, r] is strictly below the
//      same line (otherwise x and R would be collinear with r and R
//      would not be visible).  Hence for any p in [a, b] and q > b+1
//      the segment p-q crosses the line L-R strictly below h[R], so R
//      blocks the view: no guard right of b+1 can watch the block.
//      Guards left of a cannot watch it either (they only look left).
//      So a block only depends on guards in [a, b+1]:
//          cost([a,b]) = min(dp[a][b], dp[a][b+1])
//      (never use b+1, or also use the visible point b+1).
//   4) Different blocks use disjoint ranges [a, b+1], and all visible
//      points are already covered by the guard at r, so
//          dp[l][r] = 1 + sum over blocks of min(dp[a][b], dp[a][b+1]).
//      For a fixed r we scan l downwards, so every needed dp value has
//      a smaller right endpoint and is already computed.
//
// Complexity: O(n^2) time, O(n^2) memory (n <= 5000).  fileIo is empty.

#include <cstdio>
#include <algorithm>

using namespace std;

static const int MAXN = 5005;

static int dp[MAXN][MAXN];   // dp[l][r]: answer for interval [l, r]
static unsigned char seen[MAXN]; // seen[l]: pavilion l is visible from r
static long long h[MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%lld", &h[i]);

    long long answer = 0;

    for (int r = 1; r <= n; ++r) {
        // Visibility from r.  l = r-1 is always visible (adjacent).
        // seen[r] is a sentinel 0: it makes the first "block" contribution
        // at l = r-1 equal to min(dp[r][0], dp[r][1]) = 0.
        seen[r] = 0;
        if (r >= 2) {
            seen[r - 1] = 1;
            long long mnNum = h[r] - h[r - 1]; // running min slope, numerator
            long long mnDen = 1;               // running min slope, denominator
            for (int l = r - 2; l >= 1; --l) {
                long long num = h[r] - h[l];
                long long den = r - l;         // den > 0 always
                // num/den < mnNum/mnDen  <=>  num*mnDen < mnNum*den
                if (num * mnDen < mnNum * den) {
                    seen[l] = 1;
                    mnNum = num;
                    mnDen = den;
                } else {
                    seen[l] = 0;
                }
            }
        }

        dp[r][r] = 1;
        int guards = 1; // guard at r
        int blockRight = 0; // rightmost pavilion of the still-open hidden block

        for (int l = r - 1; l >= 1; --l) {
            if (seen[l]) {
                // l is covered by the guard at r; if l+1 is hidden, the
                // block [l+1, blockRight] ends just before this visible l.
                if (!seen[l + 1])
                    guards += min(dp[l + 1][blockRight], dp[l + 1][blockRight + 1]);
                dp[l][r] = guards;
            } else {
                // l is hidden; if l+1 is visible, l is the right end of a
                // new hidden block.
                if (seen[l + 1]) blockRight = l;
                dp[l][r] = guards + min(dp[l][blockRight], dp[l][blockRight + 1]);
            }
            answer ^= dp[l][r];
        }
        answer ^= dp[r][r];
    }

    printf("%lld\n", answer);
    return 0;
}
