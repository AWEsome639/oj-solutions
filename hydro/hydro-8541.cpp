// Hydro 8541 / luogu P4514  "Seven Minutes of God Creating Problems"
//
// TASK
//   An n x m zero matrix.  Two operations, read until EOF:
//     L a b c d v : add v to every cell of the rectangle [a..c] x [b..d]
//     k a b c d   : print the sum of that rectangle
//   n,m <= 2048, at most 2*10^5 operations, -500 <= v <= 500.
//   Every printed answer fits in a signed 32-bit integer; intermediate
//   quantities are explicitly NOT guaranteed to fit.
//
// DERIVATION
//   1) 2D difference.  Define
//          D[i][j] = A[i][j] - A[i-1][j] - A[i][j-1] + A[i-1][j-1].
//      Then A[i][j] = sum_{x<=i, y<=j} D[x][y]  (a 2D prefix sum of D), and
//      adding v on [a..c] x [b..d] is exactly four point updates on D:
//          D[a][b] += v, D[c+1][b] -= v, D[a][d+1] -= v, D[c+1][d+1] += v,
//      because each cell of the rectangle is covered once by the 2D prefix sum
//      of those four deltas and every cell outside is covered zero times.
//      (c+1 = n+1 or d+1 = m+1 is harmless: such a delta only influences
//       queries with x >= n+1 or y >= m+1, which never occur.)
//
//   2) Prefix sum of A, expanded through D:
//          S(X,Y) = sum_{i<=X,j<=Y} A[i][j]
//                 = sum_{x<=X,y<=Y} D[x][y] * (X-x+1) * (Y-y+1)
//                 = (X+1)(Y+1) * sum D
//                   - (Y+1)     * sum x*D
//                   - (X+1)     * sum y*D
//                   +             sum x*y*D.
//      So four Fenwick trees over the same D are enough: tree t1 stores D,
//      t2 stores x*D, t3 stores y*D, t4 stores x*y*D.  A point update of D
//      writes the same value into each tree scaled by its own weight, and a
//      prefix query sums the four trees and combines them with the formula.
//
//   3) Rectangle sum by inclusion-exclusion:
//          R(a,b,c,d) = S(c,d) - S(a-1,d) - S(c,b-1) + S(a-1,b-1).
//
// COMPLEXITY
//   point update  O(log n * log m); one L = 4 point updates,
//   one k = 4 prefix sums.  Total O(Q log n log m), memory
//   O(n*m) = 4 trees * (n+2)*(m+2) * 8 bytes = 134.5 MB (~128 MiB)
//   at 2048x2048; measured peak RSS 129.6 MiB.
//
// OVERFLOW
//   Answers fit in int, but sum(x*y*D) can reach ~2048*2048*500 per update,
//   far beyond int32, so every accumulator and every tree node is 64-bit.
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;

static int n, m, H, W, stride;
static vector<ll> t1, t2, t3, t4;

// Point update D[x][y] += v in all four weighted trees.
static inline void pointAdd(int x, int y, ll v) {
    // The weight of a Fenwick node is the weight of the ELEMENT it covers:
    // a node aggregates many positions, so x, y here are the update position,
    // never the node index (multiplying by the node index double-counts).
    ll wx = v * (ll)x;
    ll wy = v * (ll)y;
    ll wxy = wx * (ll)y;
    for (int i = x; i <= H; i += i & -i) {
        int base = i * stride;
        for (int j = y; j <= W; j += j & -j) {
            int p = base + j;
            t1[p] += v;
            t2[p] += wx;
            t3[p] += wy;
            t4[p] += wxy;
        }
    }
}

// S(x,y) = sum of A over [1..x] x [1..y].
static inline ll prefixSum(int x, int y) {
    if (x <= 0 || y <= 0) return 0;
    ll s1 = 0, s2 = 0, s3 = 0, s4 = 0;
    for (int i = x; i > 0; i -= i & -i) {
        int base = i * stride;
        for (int j = y; j > 0; j -= j & -j) {
            int p = base + j;
            s1 += t1[p];
            s2 += t2[p];
            s3 += t3[p];
            s4 += t4[p];
        }
    }
    return (ll)(x + 1) * (y + 1) * s1
         - (ll)(y + 1) * s2
         - (ll)(x + 1) * s3
         + s4;
}

static inline ll rectSum(int a, int b, int c, int d) {
    return prefixSum(c, d) - prefixSum(a - 1, d)
         - prefixSum(c, b - 1) + prefixSum(a - 1, b - 1);
}

int main() {
    char tag[16];
    if (scanf("%15s %d %d", tag, &n, &m) != 3) return 0;
    H = n + 1;
    W = m + 1;
    stride = W + 1;
    size_t sz = (size_t)(H + 1) * (size_t)stride;
    t1.assign(sz, 0);
    t2.assign(sz, 0);
    t3.assign(sz, 0);
    t4.assign(sz, 0);

    char op[16];
    while (scanf("%15s", op) == 1) {
        if (op[0] == 'L') {
            int a, b, c, d;
            ll v;
            if (scanf("%d %d %d %d %lld", &a, &b, &c, &d, &v) != 5) break;
            if (a > c) swap(a, c);
            if (b > d) swap(b, d);
            pointAdd(a, b, v);
            pointAdd(c + 1, b, -v);
            pointAdd(a, d + 1, -v);
            pointAdd(c + 1, d + 1, v);
        } else if (op[0] == 'k') {
            int a, b, c, d;
            if (scanf("%d %d %d %d", &a, &b, &c, &d) != 4) break;
            if (a > c) swap(a, c);
            if (b > d) swap(b, d);
            printf("%lld\n", rectSum(a, b, c, d));
        }
    }
    return 0;
}
