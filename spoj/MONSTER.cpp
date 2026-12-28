// SPOJ MONSTER - Monster Trap
// Exact planar-graph solution:
//   1. Collect all segment endpoints and pairwise proper intersection points
//      as exact rational numbers (x/d, y/d).
//   2. Split every segment at all vertices lying on it -> planar straight-line graph.
//   3. Traverse all faces with half-edges (face kept on the left).
//   4. Compute the exact winding number of each face walk around the origin.
//      The origin is sealed iff some face walk (a bounded face, oriented CCW)
//      has winding number > 0 around the origin.
#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using i128 = __int128_t;

struct Seg {
    i64 ax, ay, bx, by;
};

static inline i128 crossv(i128 ax, i128 ay, i128 bx, i128 by) {
    return ax * by - ay * bx;
}

// Rational point (x/d, y/d), d > 0, gcd(|x|,|y|,d) = 1.
struct Vertex {
    i64 x, y, d;
};

static Vertex makeVertex(i128 x, i128 y, i128 d) {
    if (d < 0) {
        x = -x;
        y = -y;
        d = -d;
    }
    i64 xx = (i64)x;
    i64 yy = (i64)y;
    i64 dd = (i64)d;
    i64 g = std::gcd(std::gcd(std::llabs(xx), std::llabs(yy)), dd);
    if (g > 1) {
        xx /= g;
        yy /= g;
        dd /= g;
    }
    return Vertex{xx, yy, dd};
}

static bool vertexLess(const Vertex& a, const Vertex& b) {
    i128 l = (i128)a.x * b.d;
    i128 r = (i128)b.x * a.d;
    if (l != r) return l < r;
    l = (i128)a.y * b.d;
    r = (i128)b.y * a.d;
    return l < r;
}

static bool vertexEqual(const Vertex& a, const Vertex& b) {
    return (i128)a.x * b.d == (i128)b.x * a.d &&
           (i128)a.y * b.d == (i128)b.y * a.d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        if (n == 0) break;
        vector<Seg> segs(n);
        for (int i = 0; i < n; ++i) {
            cin >> segs[i].ax >> segs[i].ay >> segs[i].bx >> segs[i].by;
        }

        // ---------- 1. Collect vertices ----------
        vector<Vertex> verts;
        verts.reserve(2 * n + n * (n - 1) / 2);
        for (int i = 0; i < n; ++i) {
            verts.push_back(makeVertex(segs[i].ax, segs[i].ay, 1));
            verts.push_back(makeVertex(segs[i].bx, segs[i].by, 1));
        }
        for (int i = 0; i < n; ++i) {
            i64 rx = segs[i].bx - segs[i].ax;
            i64 ry = segs[i].by - segs[i].ay;
            for (int j = i + 1; j < n; ++j) {
                i64 sx = segs[j].bx - segs[j].ax;
                i64 sy = segs[j].by - segs[j].ay;
                i128 den = crossv(rx, ry, sx, sy);
                if (den == 0) continue;  // parallel/collinear: touches only at endpoints (if at all)
                i64 cx = segs[j].ax, cy = segs[j].ay;
                i128 wx = (i128)cx - segs[i].ax;
                i128 wy = (i128)cy - segs[i].ay;
                i128 tn = crossv(wx, wy, sx, sy);
                i128 un = crossv(wx, wy, rx, ry);
                if (den < 0) {
                    den = -den;
                    tn = -tn;
                    un = -un;
                }
                if (tn < 0 || tn > den || un < 0 || un > den) continue;
                i128 px = (i128)segs[i].ax * den + tn * rx;
                i128 py = (i128)segs[i].ay * den + tn * ry;
                verts.push_back(makeVertex(px, py, den));
            }
        }

        sort(verts.begin(), verts.end(), vertexLess);
        {
            vector<Vertex> uniq;
            uniq.reserve(verts.size());
            for (const Vertex& v : verts) {
                if (uniq.empty() || !vertexEqual(uniq.back(), v)) uniq.push_back(v);
            }
            verts.swap(uniq);
        }
        const int V = (int)verts.size();

        // ---------- 2. Split segments at all vertices on them ----------
        set<pair<int, int>> edgeSet;
        for (int i = 0; i < n; ++i) {
            const Seg& s = segs[i];
            i64 dx = s.bx - s.ax;
            i64 dy = s.by - s.ay;
            vector<int> on;
            for (int v = 0; v < V; ++v) {
                const Vertex& p = verts[v];
                i128 rx = (i128)p.x - (i128)s.ax * p.d;  // d * (P.x - A.x)
                i128 ry = (i128)p.y - (i128)s.ay * p.d;  // d * (P.y - A.y)
                if (rx * dy - ry * dx != 0) continue;    // not on supporting line
                i128 dot = rx * dx + ry * dy;
                if (dot < 0) continue;
                i128 len2 = (i128)dx * dx + (i128)dy * dy;
                if (dot > (i128)p.d * len2) continue;
                on.push_back(v);
            }
            // Choose the dominant axis; it is strictly monotone along the segment.
            // (If dx == 0 then dy != 0, so the y-axis is usable.)
            bool useX = (dx != 0 && std::llabs(dx) >= std::llabs(dy));
            sort(on.begin(), on.end(), [&](int a, int b) {
                if (useX) {
                    return (i128)verts[a].x * verts[b].d < (i128)verts[b].x * verts[a].d;
                } else {
                    return (i128)verts[a].y * verts[b].d < (i128)verts[b].y * verts[a].d;
                }
            });
            i64 dirMain = useX ? dx : dy;
            if (dirMain < 0) reverse(on.begin(), on.end());
            for (int k = 0; k + 1 < (int)on.size(); ++k) {
                int u = on[k], w = on[k + 1];
                if (u == w) continue;
                if (u > w) swap(u, w);
                edgeSet.insert({u, w});
            }
        }

        // ---------- 3. Build half-edges ----------
        vector<pair<int, int>> edges(edgeSet.begin(), edgeSet.end());
        const int E = (int)edges.size();
        const int H = 2 * E;
        vector<int> from(H), to(H);
        vector<vector<int>> out(V);
        for (int e = 0; e < E; ++e) {
            int u = edges[e].first, v = edges[e].second;
            from[2 * e] = u;
            to[2 * e] = v;
            from[2 * e + 1] = v;
            to[2 * e + 1] = u;
            out[u].push_back(2 * e);
            out[v].push_back(2 * e + 1);
        }

        vector<i128> dirx(H), diry(H);
        for (int h = 0; h < H; ++h) {
            int u = from[h], v = to[h];
            // direction of (P_v - P_u), scaled by positive denominator v.d * u.d
            dirx[h] = (i128)verts[v].x * verts[u].d - (i128)verts[u].x * verts[v].d;
            diry[h] = (i128)verts[v].y * verts[u].d - (i128)verts[u].y * verts[v].d;
        }

        auto halfPlane = [](i128 x, i128 y) -> int {
            return (y > 0 || (y == 0 && x > 0)) ? 0 : 1;
        };
        for (int v = 0; v < V; ++v) {
            sort(out[v].begin(), out[v].end(), [&](int a, int b) {
                int ha = halfPlane(dirx[a], diry[a]);
                int hb = halfPlane(dirx[b], diry[b]);
                if (ha != hb) return ha < hb;
                i128 c = crossv(dirx[a], diry[a], dirx[b], diry[b]);
                if (c != 0) return c > 0;
                return a < b;
            });
        }
        vector<int> pos(H);
        for (int v = 0; v < V; ++v) {
            for (int i = 0; i < (int)out[v].size(); ++i) pos[out[v][i]] = i;
        }
        vector<int> nxt(H);
        for (int h = 0; h < H; ++h) {
            int v = to[h];
            int rev = h ^ 1;
            const vector<int>& lst = out[v];
            int deg = (int)lst.size();
            int p = pos[rev];
            nxt[h] = lst[(p - 1 + deg) % deg];  // next edge clockwise from reverse edge
        }

        // ---------- 4. Traverse faces & exact winding number around origin ----------
        vector<char> vis(H, 0);
        bool trapped = false;
        for (int h0 = 0; h0 < H && !trapped; ++h0) {
            if (vis[h0]) continue;
            i64 wn = 0;
            int h = h0;
            do {
                vis[h] = 1;
                int u = from[h], v = to[h];
                i64 uy = verts[u].y, vy = verts[v].y;
                if (uy <= 0 && vy > 0) {
                    // upward crossing of y = 0; den = vy*u.d - uy*v.d > 0
                    i128 num = (i128)verts[u].x * verts[v].y - (i128)verts[v].x * verts[u].y;
                    if (num > 0) ++wn;
                } else if (uy > 0 && vy <= 0) {
                    // downward crossing; den = vy*u.d - uy*v.d < 0
                    i128 num = (i128)verts[u].x * verts[v].y - (i128)verts[v].x * verts[u].y;
                    if (num < 0) --wn;
                }
                // horizontal edges (uy == vy == 0) never cross (half-open rule)
                h = nxt[h];
            } while (h != h0);
            if (wn > 0) trapped = true;
        }

        cout << (trapped ? "yes" : "no") << '\n';
    }
    return 0;
}
