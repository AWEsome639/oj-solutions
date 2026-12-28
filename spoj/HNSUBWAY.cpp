// SPOJ HNSUBWAY - Hanoi subway
// For every subway line (a straight segment between two stations) compute the
// total length lying inside the union of the convex resident blocks (boundary
// counts as inside).  Travel time on the line is in/v1 + out/v2.  Then run
// Floyd-Warshall and pick the station minimising the maximum distance to any
// other station.  Output floor(tmax * 100).
//
// Intersection of a segment with a convex polygon is computed exactly with
// integer arithmetic (rational parameter bounds) so boundary/collinear cases
// are handled robustly; the union of the (at most T) intervals is merged
// exactly before converting to long double lengths.
#include <bits/stdc++.h>
using namespace std;

struct Pt {
    long long x, y;
};

// (b - a) x (c - a); coordinates are <= 10000, so |result| <= 8e8 fits int64.
static inline long long cross3(const Pt &a, const Pt &b, const Pt &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// (b - a) x d
static inline long long crossVec(const Pt &a, const Pt &b, long long dx, long long dy) {
    return (b.x - a.x) * dy - (b.y - a.y) * dx;
}

struct Frac {
    long long num, den; // den > 0
};

static inline int cmpFrac(const Frac &a, const Frac &b) {
    __int128 l = (__int128)a.num * b.den;
    __int128 r = (__int128)b.num * a.den;
    if (l < r) return -1;
    if (l > r) return 1;
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int datasets;
    if (!(cin >> datasets)) return 0;
    if (datasets < 0) datasets = 0;

    const long double INF = 1e100L;

    for (int ds = 0; ds < datasets; ++ds) {
        int M, K, T, v1, v2;
        if (!(cin >> M >> K >> T >> v1 >> v2)) break;
        if (M <= 0) {
            cout << 0 << '\n';
            continue;
        }
        if (v1 <= 0) v1 = 1;
        if (v2 <= v1) v2 = v1 + 1;

        vector<Pt> st(M);
        for (int i = 0; i < M; ++i) {
            if (!(cin >> st[i].x >> st[i].y)) { st[i] = {0, 0}; }
        }

        vector<pair<int, int>> edges;
        edges.reserve(K);
        for (int i = 0; i < K; ++i) {
            int a, b;
            if (!(cin >> a >> b)) { a = b = 1; }
            --a; --b;
            if (a < 0 || a >= M || b < 0 || b >= M) continue;
            edges.emplace_back(a, b);
        }

        vector<vector<Pt>> polys(T);
        for (int g = 0; g < T; ++g) {
            int n;
            if (!(cin >> n)) n = 0;
            if (n < 0) n = 0;
            polys[g].resize(n);
            for (int i = 0; i < n; ++i) {
                if (!(cin >> polys[g][i].x >> polys[g][i].y)) polys[g][i] = {0, 0};
            }
        }

        // Exact clipped parameter interval of segment S->E inside one convex polygon.
        auto clipPoly = [&](const Pt &S, long long dx, long long dy,
                            const vector<Pt> &poly, Frac &outLo, Frac &outHi) -> bool {
            int n = (int)poly.size();
            if (n < 3) return false;
            long long area2 = 0;
            for (int i = 0; i < n; ++i) {
                const Pt &a = poly[i];
                const Pt &b = poly[(i + 1) % n];
                area2 += a.x * b.y - b.x * a.y;
            }
            if (area2 == 0) return false; // degenerate polygon, zero area
            long long sgn = (area2 > 0) ? 1 : -1;

            Frac lo{0, 1}, hi{1, 1};
            for (int i = 0; i < n; ++i) {
                const Pt &a = poly[i];
                const Pt &b = poly[(i + 1) % n];
                long long c0 = sgn * cross3(a, b, S);      // sign of (b-a) x (S-a)
                long long c1 = sgn * crossVec(a, b, dx, dy); // (b-a) x D
                // Need c0 + t*c1 >= 0.
                if (c1 == 0) {
                    if (c0 < 0) return false;
                } else if (c1 > 0) {
                    Frac bound{-c0, c1};
                    if (cmpFrac(bound, lo) > 0) lo = bound;
                } else {
                    Frac bound{c0, -c1};
                    if (cmpFrac(bound, hi) < 0) hi = bound;
                }
                if (cmpFrac(lo, hi) > 0) return false;
            }
            if (cmpFrac(lo, hi) >= 0) return false; // empty or single point: zero length
            outLo = lo;
            outHi = hi;
            return true;
        };

        vector<vector<long double>> dist(M, vector<long double>(M, INF));
        for (int i = 0; i < M; ++i) dist[i][i] = 0.0L;

        for (auto &ed : edges) {
            int u = ed.first, w = ed.second;
            long long dx = st[w].x - st[u].x;
            long long dy = st[w].y - st[u].y;
            long double t;
            if (dx == 0 && dy == 0) {
                t = 0.0L;
            } else {
                vector<pair<Frac, Frac>> iv;
                iv.reserve(T);
                for (int g = 0; g < T; ++g) {
                    Frac lo, hi;
                    if (clipPoly(st[u], dx, dy, polys[g], lo, hi)) {
                        iv.emplace_back(lo, hi);
                    }
                }
                long double covered = 0.0L;
                if (!iv.empty()) {
                    sort(iv.begin(), iv.end(), [](const pair<Frac, Frac> &a, const pair<Frac, Frac> &b) {
                        int c = cmpFrac(a.first, b.first);
                        if (c != 0) return c < 0;
                        return cmpFrac(a.second, b.second) < 0;
                    });
                    Frac curLo = iv[0].first, curHi = iv[0].second;
                    auto addWidth = [&](const Frac &a, const Frac &b) {
                        covered += (long double)b.num / (long double)b.den
                                 - (long double)a.num / (long double)a.den;
                    };
                    for (size_t i = 1; i < iv.size(); ++i) {
                        if (cmpFrac(iv[i].first, curHi) <= 0) {
                            if (cmpFrac(iv[i].second, curHi) > 0) curHi = iv[i].second;
                        } else {
                            addWidth(curLo, curHi);
                            curLo = iv[i].first;
                            curHi = iv[i].second;
                        }
                    }
                    addWidth(curLo, curHi);
                }
                if (covered < 0.0L) covered = 0.0L;
                if (covered > 1.0L) covered = 1.0L;
                long double len = sqrtl((long double)dx * (long double)dx +
                                        (long double)dy * (long double)dy);
                t = len * (covered / (long double)v1 + (1.0L - covered) / (long double)v2);
            }
            if (t < dist[u][w]) {
                dist[u][w] = t;
                dist[w][u] = t;
            }
        }

        // Floyd-Warshall
        for (int k = 0; k < M; ++k) {
            for (int i = 0; i < M; ++i) {
                if (dist[i][k] >= INF / 2) continue;
                for (int j = 0; j < M; ++j) {
                    long double nd = dist[i][k] + dist[k][j];
                    if (nd < dist[i][j]) dist[i][j] = nd;
                }
            }
        }

        long double ans = INF;
        for (int i = 0; i < M; ++i) {
            long double ecc = 0.0L;
            for (int j = 0; j < M; ++j) {
                if (dist[i][j] > ecc) ecc = dist[i][j];
            }
            if (ecc < ans) ans = ecc;
        }

        if (ans >= INF / 2) {
            // Disconnected graph (not expected by the statement): no finite answer.
            cout << -1 << '\n';
        } else {
            long long out = (long long)floorl(ans * 100.0L + 1e-9L);
            cout << out << '\n';
        }
    }
    return 0;
}
