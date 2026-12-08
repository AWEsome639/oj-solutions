// LibreOJ #10019 「一本通 1.3 例 2」生日蛋糕  (NOI 1999 / POJ 1190)
//
// Volume  V = pi * N,  M layers,  R_1 > R_2 > ... > R_M,  H_1 > ... > H_M.
// Exposed outer area (bottom face of layer 1 excluded) is
//     Q = pi * ( R_1^2 + sum_{i=1..M} 2*R_i*H_i ),
// because the horizontal faces telescope: R_M^2 + sum(R_i^2 - R_{i+1}^2) = R_1^2.
// So S = R_1^2 + sum 2*R_i*H_i must be minimised subject to sum R_i^2*H_i = N.
//
// Search: iterative-deepening DFS, bottom layer first, radii/heights descending.
// Pruning (all of them are needed to stay inside the 1 s limit):
//   (1) volume feasibility      : v < minV[m]                     -> cut
//   (2) lateral-area lower bnd  : s + minS[m] >= best             -> cut
//   (3) volume/area lower bnd   : s + 2*v/maxr >= best            -> cut
//   (4) radius window           : r in [m, min(maxr, isqrt(v/m))]
//   (5) height window           : h in [m, min(maxh, (v-minV[m-1])/r^2)]
//   (6) leftover-volume ceiling : v - r^2*h > (h-1)*sum_{i=1..m-1} (r-i)^2 -> break
//   (7) enumerate r, h downwards (big cylinders first, minimal area per volume)
//
// C++14, no <bits/stdc++.h>.

#include <cstdio>
#include <cmath>
#include <algorithm>

namespace {

const int MAXM = 24;
const int INF = 0x3f3f3f3f;

int N, M;
int best;

int minV[MAXM];   // minV[k] = minimal volume of k strictly nested layers
int minS[MAXM];   // minS[k] = minimal lateral area of k such layers (base excluded)

// 1^2 + 2^2 + ... + n^2
inline int ssq(int n) {
    if (n <= 0) return 0;
    return (int)((long long)n * (n + 1) * (2 * n + 1) / 6);
}

// floor(sqrt(x)) without floating point surprises
inline int isqrt(int x) {
    int r = (int)std::sqrt((double)x);
    while ((long long)(r + 1) * (r + 1) <= (long long)x) ++r;
    while (r > 0 && (long long)r * r > (long long)x) --r;
    return r;
}

// m   : layers still to be placed (the current one is the m-th counted from the top)
// v   : volume still to be filled
// s   : surface accumulated so far (base of layer 1 already included once)
// maxr: every remaining radius is <= maxr
// maxh: every remaining height is <= maxh
void dfs(int m, int v, int s, int maxr, int maxh) {
    if (m == 0) {
        if (v == 0 && s < best) best = s;
        return;
    }
    if (v < minV[m]) return;                 // (1)
    if (maxr < m || maxh < m) return;        // need m distinct positive radii/heights
    if (s + minS[m] >= best) return;         // (2)
    if (s + 2 * v / maxr >= best) return;    // (3)

    const int rhi = std::min(maxr, isqrt(v / m));   // r*r*m <= v  because h >= m
    for (int r = rhi; r >= m; --r) {
        const int rr = r * r;
        const int hhi = std::min(maxh, (v - minV[m - 1]) / rr);
        const int base = (m == M) ? rr : 0;         // only the bottom disc is exposed once
        for (int h = hhi; h >= m; --h) {
            const long long remV = (long long)v - (long long)rr * h;
            if (remV < 0) continue;                 // cannot happen, kept for safety
            // Largest volume the remaining m-1 layers can still occupy:
            // radii <= r-1, heights <= h-1, so <= (h-1) * sum_{i=1..m-1} (r-i)^2.
            const long long cap = (long long)(h - 1) * (ssq(r - 1) - ssq(r - m));
            if (remV > cap) break;                  // (6) smaller h only makes it worse
            const int ns = s + 2 * r * h + base;
            if (ns + minS[m - 1] >= best) continue; // cheap look-ahead
            dfs(m - 1, (int)remV, ns, r - 1, h - 1);
        }
    }
}

}  // namespace

int main() {
    if (std::scanf("%d %d", &N, &M) != 2) return 0;

    // A k-layer cake needs radii/heights k,k-1,...,1 at best, i.e. sum i^3 in volume.
    for (int k = 0; k <= MAXM - 1; ++k) {
        const int t = k * (k + 1) / 2;
        minV[k] = t * t;
        minS[k] = 2 * ssq(k);
    }

    best = INF;
    if (M <= MAXM - 1 && N >= minV[M] && M <= N) {
        dfs(M, N, 0, isqrt(N), N);
    }
    std::printf("%d\n", best == INF ? 0 : best);
    return 0;
}
