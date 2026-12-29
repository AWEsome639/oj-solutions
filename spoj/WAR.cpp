#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
struct Pt { ll x, y; };
static lll cross(const Pt& a, const Pt& b, const Pt& c) {
    // (b-a) x (c-a)
    return (lll)(b.x - a.x) * (c.y - a.y) - (lll)(b.y - a.y) * (c.x - a.x);
}
static bool pointInPoly(const vector<Pt>& poly, const Pt& p) {
    // strict interior test via winding number, exact integer
    int wn = 0;
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) {
        const Pt& a = poly[i];
        const Pt& b = poly[(i + 1) % n];
        if (a.y <= p.y) {
            if (b.y > p.y && cross(a, b, p) > 0) wn++;
        } else {
            if (b.y <= p.y && cross(a, b, p) < 0) wn--;
        }
    }
    return wn != 0;
}

static bool pointInWalk(const vector<int>& ids, const vector<Pt>& verts, const Pt& p) {
    int wn = 0;
    int n = (int)ids.size();
    for (int i = 0; i < n; i++) {
        const Pt& a = verts[ids[i]];
        const Pt& b = verts[ids[(i + 1) % n]];
        if (a.y <= p.y) {
            if (b.y > p.y && cross(a, b, p) > 0) wn++;
        } else {
            if (b.y <= p.y && cross(a, b, p) < 0) wn--;
        }
    }
    return wn != 0;
}
struct DSU {
    vector<int> p;
    void init(int n) { p.resize(n); iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) p[b] = a; }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    while (true) {
        int n, m;
        cin >> n >> m;
        if ((n == 0 && m == 0) || !cin) break;
        vector<Pt> caps(n + 1);
        for (int i = 1; i <= n; i++) cin >> caps[i].x >> caps[i].y;
        vector<pair<Pt, Pt> > segs(m);
        map<pair<ll,ll>, int> vid;
        vector<Pt> verts;
        auto getV = [&](ll x, ll y) -> int {
            pair<ll,ll> key = make_pair(x, y);
            auto it = vid.find(key);
            if (it != vid.end()) return it->second;
            int id = (int)verts.size();
            vid[key] = id;
            verts.push_back(Pt{x, y});
            return id;
        };
        vector<pair<int,int> > edges(m);
        for (int i = 0; i < m; i++) {
            ll x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            segs[i] = make_pair(Pt{x1, y1}, Pt{x2, y2});
            int u = getV(x1, y1), v = getV(x2, y2);
            edges[i] = make_pair(u, v);
        }
        int V = (int)verts.size();
        // half edges: 2*i (u->v), 2*i+1 (v->u)
        vector<int> heFrom(2 * m), heTo(2 * m);
        vector<vector<int> > out(V);
        DSU dsu; dsu.init(V);
        for (int i = 0; i < m; i++) {
            int u = edges[i].first, v = edges[i].second;
            heFrom[2 * i] = u; heTo[2 * i] = v;
            heFrom[2 * i + 1] = v; heTo[2 * i + 1] = u;
            out[u].push_back(2 * i);
            out[v].push_back(2 * i + 1);
            dsu.unite(u, v);
        }
        auto upperHalf = [&](int he) -> int {
            const Pt& a = verts[heFrom[he]];
            const Pt& b = verts[heTo[he]];
            ll dx = b.x - a.x, dy = b.y - a.y;
            return (dy > 0 || (dy == 0 && dx > 0)) ? 0 : 1;
        };
        vector<int> posInOut(2 * m);
        for (int v = 0; v < V; v++) {
            auto& vec = out[v];
            sort(vec.begin(), vec.end(), [&](int h1, int h2) {
                int hf1 = upperHalf(h1), hf2 = upperHalf(h2);
                if (hf1 != hf2) return hf1 < hf2;
                const Pt& a = verts[v];
                const Pt& b1 = verts[heTo[h1]];
                const Pt& b2 = verts[heTo[h2]];
                lll cr = (lll)(b1.x - a.x) * (b2.y - a.y) - (lll)(b1.y - a.y) * (b2.x - a.x);
                if (cr != 0) return cr > 0;
                // same direction (collinear duplicates) fallback id
                return h1 < h2;
            });
            for (int i = 0; i < (int)vec.size(); i++) posInOut[vec[i]] = i;
        }
        vector<int> nxt(2 * m);
        for (int h = 0; h < 2 * m; h++) {
            int v = heTo[h];
            int rev = h ^ 1;
            auto& vec = out[v];
            int deg = (int)vec.size();
            int pos = posInOut[rev];
            // face on left: previous edge in CCW order
            nxt[h] = vec[(pos - 1 + deg) % deg];
        }
        vector<int> walkOf(2 * m, -1);
        vector<vector<int> > walkPolys; // vertices of walk
        vector<lll> walkArea;
        vector<int> walkComp;
        vector<char> isPositive;
        for (int h = 0; h < 2 * m; h++) {
            if (walkOf[h] != -1) continue;
            int wid = (int)walkPolys.size();
            vector<int> vs;
            int cur = h;
            lll area = 0;
            do {
                walkOf[cur] = wid;
                int u = heFrom[cur], v = heTo[cur];
                vs.push_back(u);
                area += (lll)verts[u].x * verts[v].y - (lll)verts[u].y * verts[v].x;
                cur = nxt[cur];
            } while (cur != h);
            walkPolys.push_back(vs);
            walkArea.push_back(area);
            walkComp.push_back(dsu.find(heFrom[h]));
            isPositive.push_back(area > 0);
        }
        int W = (int)walkPolys.size();
        // area2 magnitude for choosing innermost containing
        auto absArea = [&](int w) -> lll { return walkArea[w] > 0 ? walkArea[w] : -walkArea[w]; };
        // map positive walks to face cells; find containing face for point among positive walks (optionally excluding comp)
        auto findContainingFace = [&](const Pt& p, int excludeComp) -> int {
            int best = -1;
            for (int w = 0; w < W; w++) {
                if (!isPositive[w]) continue;
                if (excludeComp >= 0 && walkComp[w] == excludeComp) continue;
                if (pointInWalk(walkPolys[w], verts, p)) {
                    if (best == -1 || absArea(w) < absArea(best)) best = w;
                }
            }
            return best;
        };
        // Determine parent face for each walk
        vector<int> faceOfWalk(W, -1);
        // positive walks get face id = their walk index? use walk index as face id too; wasteland = -1
        for (int w = 0; w < W; w++) {
            if (isPositive[w]) faceOfWalk[w] = w;
        }
        for (int w = 0; w < W; w++) {
            if (isPositive[w]) continue;
            // exterior walk of a component; pick any vertex of it
            int vidx = walkPolys[w][0];
            Pt p = verts[vidx];
            int par = findContainingFace(p, walkComp[w]);
            faceOfWalk[w] = par; // -1 => wasteland
        }
        // map each capital to innermost positive walk containing it
        vector<int> walkState(W, 0); // state id assigned to positive walk face
        for (int s = 1; s <= n; s++) {
            int w = findContainingFace(caps[s], -1);
            if (w >= 0) walkState[w] = s;
        }
        // for each segment, left faces of its two halfedges
        vector<vector<char> > enemy(n + 1, vector<char>(n + 1, 0));
        for (int i = 0; i < m; i++) {
            int w1 = walkOf[2 * i], w2 = walkOf[2 * i + 1];
            int f1 = faceOfWalk[w1], f2 = faceOfWalk[w2];
            if (f1 == f2) continue;
            int s1 = (f1 >= 0) ? walkState[f1] : 0;
            int s2 = (f2 >= 0) ? walkState[f2] : 0;
            if (s1 > 0 && s2 > 0 && s1 != s2) {
                enemy[s1][s2] = enemy[s2][s1] = 1;
            }
        }
        for (int i = 1; i <= n; i++) {
            vector<int> e;
            for (int j = 1; j <= n; j++) if (enemy[i][j]) e.push_back(j);
            cout << e.size();
            for (int x : e) cout << ' ' << x;
            cout << '\n';
        }
    }
    return 0;
}
