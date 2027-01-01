#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

static inline long long cross(const P &o, const P &a, const P &b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

static inline bool onSeg(const P &a, const P &b, const P &p) {
    if (cross(a, b, p) != 0) return false;
    return p.x >= min(a.x, b.x) && p.x <= max(a.x, b.x) &&
           p.y >= min(a.y, b.y) && p.y <= max(a.y, b.y);
}

// segment AB intersects segment CD (including endpoint contact / collinear touch)
static inline bool segIntersect(const P &a, const P &b, const P &c, const P &d) {
    long long c1 = cross(a, b, c), c2 = cross(a, b, d);
    long long c3 = cross(c, d, a), c4 = cross(c, d, b);
    if (((c1 > 0 && c2 < 0) || (c1 < 0 && c2 > 0)) &&
        ((c3 > 0 && c4 < 0) || (c3 < 0 && c4 > 0)))
        return true;
    if (onSeg(a, b, c) || onSeg(a, b, d) || onSeg(c, d, a) || onSeg(c, d, b))
        return true;
    return false;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N, M, K;
        scanf("%d %d %d", &N, &M, &K);
        int n = N + 1;              // node 0 = house, 1..N leaves
        vector<P> pt(n);
        pt[0].x = 0; pt[0].y = 0;
        for (int i = 1; i <= N; ++i) scanf("%lld %lld", &pt[i].x, &pt[i].y);
        vector<P> s1(M), s2(M);
        for (int i = 0; i < M; ++i)
            scanf("%lld %lld %lld %lld", &s1[i].x, &s1[i].y, &s2[i].x, &s2[i].y);

        vector<vector<double>> dist(n, vector<double>(n, 0.0));
        vector<vector<int>> jump(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i == j) { dist[i][j] = 0; jump[i][j] = 0; continue; }
                double dx = (double)(pt[i].x - pt[j].x);
                double dy = (double)(pt[i].y - pt[j].y);
                dist[i][j] = sqrt(dx * dx + dy * dy);
                int cnt = 0;
                for (int s = 0; s < M; ++s)
                    if (segIntersect(pt[i], pt[j], s1[s], s2[s])) ++cnt;
                jump[i][j] = cnt;
            }
        }

        int full = (1 << n) - 1;
        const double INF = 1e18;
        // g[mask][j][k]: min remaining distance to visit all unvisited leaves,
        // already having used k jumps, from mask/end j. INF if infeasible.
        vector<vector<vector<double>>> g(
            1 << n, vector<vector<double>>(n, vector<double>(K + 1, INF)));
        for (int j = 0; j < n; ++j)
            for (int k = 0; k <= K; ++k) g[full][j][k] = 0.0;

        for (int mask = full - 1; mask >= 1; --mask) {
            for (int j = 0; j < n; ++j) {
                if (!(mask & (1 << j))) continue;
                for (int k = 0; k <= K; ++k) {
                    double best = INF;
                    for (int l = 1; l < n; ++l) {
                        if (mask & (1 << l)) continue;
                        int nk = k + jump[j][l];
                        if (nk > K) continue;
                        if (g[mask | (1 << l)][l][nk] >= INF) continue;
                        double cand = dist[j][l] + g[mask | (1 << l)][l][nk];
                        if (cand < best) best = cand;
                    }
                    g[mask][j][k] = best;
                }
            }
        }

        double best = g[1 << 0][0][0];
        printf("Scenario #%d: ", tc);
        if (best >= INF / 2) {
            printf("-1\n");
            continue;
        }
        printf("%.3f\n", best);

        // greedy lexicographically smallest path among optimal-distance routes
        vector<int> path;
        int mask = 1 << 0, j = 0, k = 0;
        double walked = 0.0;
        path.push_back(0);
        while (mask != full) {
            for (int l = 1; l < n; ++l) {
                if (mask & (1 << l)) continue;
                int nk = k + jump[j][l];
                if (nk > K) continue;
                double rem = g[mask | (1 << l)][l][nk];
                if (rem >= INF / 2) continue;
                if (walked + dist[j][l] + rem > best + 1e-9) continue;
                path.push_back(l);
                mask |= (1 << l);
                walked += dist[j][l];
                j = l; k = nk;
                break;
            }
        }
        for (size_t i = 0; i < path.size(); ++i)
            printf("%d%c", path[i] + 0, i + 1 == path.size() ? '\n' : ' ');
    }
    return 0;
}
