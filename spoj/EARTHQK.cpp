#include <bits/stdc++.h>
using namespace std;
struct Pt { long double x, y; };
static long double cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
static long double polyArea(const vector<Pt>& p) {
    if (p.size() < 3) return 0;
    long double s = 0;
    for (size_t i = 0; i < p.size(); i++) {
        const Pt& a = p[i]; const Pt& b = p[(i + 1) % p.size()];
        s += a.x * b.y - a.y * b.x;
    }
    return fabsl(s) * 0.5L;
}
static vector<Pt> clipPoly(const vector<Pt>& poly, const Pt& A, const Pt& B) {
    vector<Pt> res;
    int n = (int)poly.size();
    if (n == 0) return res;
    const long double EPS = 1e-14L;
    for (int i = 0; i < n; i++) {
        Pt P = poly[i], Q = poly[(i + 1) % n];
        long double fP = cross(A, B, P);
        long double fQ = cross(A, B, Q);
        bool inP = fP >= -EPS;
        bool inQ = fQ >= -EPS;
        if (inP && inQ) {
            res.push_back(Q);
        } else if (inP && !inQ) {
            long double t = fP / (fP - fQ);
            res.push_back({P.x + (Q.x - P.x) * t, P.y + (Q.y - P.y) * t});
        } else if (!inP && inQ) {
            long double t = fP / (fP - fQ);
            res.push_back({P.x + (Q.x - P.x) * t, P.y + (Q.y - P.y) * t});
            res.push_back(Q);
        }
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int DS;
    if (!(cin >> DS)) return 0;
    while (DS--) {
        int N; cin >> N;
        vector<pair<long long,long long>> verts(N);
        long long minX = (1LL<<60), maxX = -(1LL<<60), minY = (1LL<<60), maxY = -(1LL<<60);
        for (int i = 0; i < N; i++) {
            cin >> verts[i].first >> verts[i].second;
            minX = min(minX, verts[i].first); maxX = max(maxX, verts[i].first);
            minY = min(minY, verts[i].second); maxY = max(maxY, verts[i].second);
        }
        long long xp, yp; cin >> xp >> yp;
        Pt P{(long double)xp, (long double)yp};
        // ensure CCW
        long long area2 = 0;
        for (int i = 0; i < N; i++) {
            auto a = verts[i]; auto b = verts[(i+1)%N];
            area2 += a.first * b.second - a.second * b.first;
        }
        if (area2 < 0) reverse(verts.begin(), verts.end());
        // build intersection of halfplanes inside bounding box
        vector<Pt> H = {
            {(long double)minX - 1, (long double)minY - 1},
            {(long double)maxX + 1, (long double)minY - 1},
            {(long double)maxX + 1, (long double)maxY + 1},
            {(long double)minX - 1, (long double)maxY + 1}
        };
        int M; cin >> M;
        for (int j = 0; j < M; j++) {
            long long x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
            Pt A{(long double)x1, (long double)y1}, B{(long double)x2, (long double)y2};
            long double side = cross(A, B, P);
            if (side < 0) swap(A, B);
            H = clipPoly(H, A, B);
            if (H.size() < 3) { H.clear(); break; }
        }
        // triangulate polygon (ear clipping)
        vector<int> idx(N); iota(idx.begin(), idx.end(), 0);
        vector<array<Pt,3>> tris;
        while (idx.size() > 3) {
            int sz = (int)idx.size();
            bool found = false;
            for (int i = 0; i < sz && !found; i++) {
                int ip = (i - 1 + sz) % sz, in = (i + 1) % sz;
                auto A = verts[idx[ip]], B = verts[idx[i]], C = verts[idx[in]];
                long long cr = (B.first - A.first) * (C.second - A.second) - (B.second - A.second) * (C.first - A.first);
                if (cr <= 0) continue;
                bool contains = false;
                for (int j = 0; j < sz; j++) {
                    if (j == ip || j == i || j == in) continue;
                    auto D = verts[idx[j]];
                    long long c1 = (B.first - A.first) * (D.second - A.second) - (B.second - A.second) * (D.first - A.first);
                    long long c2 = (C.first - B.first) * (D.second - B.second) - (C.second - B.second) * (D.first - B.first);
                    long long c3 = (A.first - C.first) * (D.second - C.second) - (A.second - C.second) * (D.first - C.first);
                    if (c1 >= 0 && c2 >= 0 && c3 >= 0) { contains = true; break; }
                }
                if (contains) continue;
                tris.push_back({Pt{(long double)A.first,(long double)A.second}, Pt{(long double)B.first,(long double)B.second}, Pt{(long double)C.first,(long double)C.second}});
                idx.erase(idx.begin() + i);
                found = true;
            }
            if (!found) {
                // fallback: pick any strictly convex vertex
                for (int i = 0; i < sz; i++) {
                    int ip = (i - 1 + sz) % sz, in = (i + 1) % sz;
                    auto A = verts[idx[ip]], B = verts[idx[i]], C = verts[idx[in]];
                    long long cr = (B.first - A.first) * (C.second - A.second) - (B.second - A.second) * (C.first - A.first);
                    if (cr > 0) {
                        tris.push_back({Pt{(long double)A.first,(long double)A.second}, Pt{(long double)B.first,(long double)B.second}, Pt{(long double)C.first,(long double)C.second}});
                        idx.erase(idx.begin() + i);
                        found = true; break;
                    }
                }
                if (!found) break;
            }
        }
        if (idx.size() == 3) {
            auto A = verts[idx[0]], B = verts[idx[1]], C = verts[idx[2]];
            tris.push_back({Pt{(long double)A.first,(long double)A.second}, Pt{(long double)B.first,(long double)B.second}, Pt{(long double)C.first,(long double)C.second}});
        }
        long double totalArea = 0;
        for (auto& tri : tris) {
            // ensure triangle CCW; verts were CCW and ears should be CCW
            long double cr = cross(tri[0], tri[1], tri[2]);
            array<Pt,3> T = tri;
            if (cr < 0) swap(T[1], T[2]);
            vector<Pt> poly = H;
            for (int e = 0; e < 3 && !poly.empty(); e++) {
                poly = clipPoly(poly, T[e], T[(e + 1) % 3]);
            }
            totalArea += polyArea(poly);
        }
        long double scaled = totalArea * 100.0L;
        long long out = (long long)floorl(scaled + 1e-8L);
        cout << out << '\n';
    }
    return 0;
}
