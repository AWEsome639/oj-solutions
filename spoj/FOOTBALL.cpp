#include <bits/stdc++.h>
using namespace std;
struct V3 { double x, y, z; };
static V3 operator-(V3 a, V3 b) { return {a.x-b.x, a.y-b.y, a.z-b.z}; }
static double dot(V3 a, V3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
static V3 cross(V3 a, V3 b) { return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x}; }
static V3 norm(V3 a) { double l = sqrt(dot(a,a)); return {a.x/l, a.y/l, a.z/l}; }
struct Face { vector<int> v; int type; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const double phi = (1.0 + sqrt(5.0)) / 2.0;
    vector<V3> ico;
    for (int a = 0; a < 2; a++) for (int b = 0; b < 2; b++) {
        double sa = a ? -1.0 : 1.0, sb = b ? -1.0 : 1.0;
        ico.push_back({0, sa, sb * phi});
        ico.push_back({sa, sb * phi, 0});
        ico.push_back({sa * phi, 0, sb});
    }
    int NI = (int)ico.size();
    vector<vector<int>> nbr(NI);
    for (int i = 0; i < NI; i++) for (int j = i + 1; j < NI; j++) {
        V3 d = ico[i] - ico[j];
        if (fabs(dot(d, d) - 4.0) < 1e-6) { nbr[i].push_back(j); nbr[j].push_back(i); }
    }
    vector<vector<int>> cyc(NI);
    for (int i = 0; i < NI; i++) {
        V3 u = norm(ico[i]);
        V3 ref = fabs(u.x) > 0.9 ? V3{0,1,0} : V3{1,0,0};
        V3 e1 = norm(cross(u, ref));
        V3 e2 = norm(cross(u, e1));
        vector<pair<double,int>> tmp;
        for (int j : nbr[i]) {
            V3 d = ico[j] - ico[i];
            double ang = atan2(dot(d, e2), dot(d, e1));
            tmp.push_back({ang, j});
        }
        sort(tmp.begin(), tmp.end());
        for (auto &pr : tmp) cyc[i].push_back(pr.second);
    }
    int tid[12][12];
    memset(tid, -1, sizeof(tid));
    vector<pair<int,int>> tv;
    for (int u = 0; u < NI; u++) for (int v : cyc[u]) {
        tid[u][v] = (int)tv.size();
        tv.push_back({u, v});
    }
    vector<Face> faces;
    // pentagons
    for (int u = 0; u < NI; u++) {
        vector<int> f;
        for (int v : cyc[u]) f.push_back(tid[u][v]);
        faces.push_back({f, 0});
    }
    // hexagons from triangles
    set<array<int,3>> seen;
    for (int u = 0; u < NI; u++) {
        for (int k = 0; k < 5; k++) {
            int v = cyc[u][k], w = cyc[u][(k+1)%5];
            array<int,3> key = {u, v, w};
            sort(key.begin(), key.end());
            if (!seen.insert(key).second) continue;
            int a = key[0], b = key[1], c = key[2];
            vector<int> f = {tid[a][b], tid[b][a], tid[b][c], tid[c][b], tid[c][a], tid[a][c]};
            faces.push_back({f, 1});
        }
    }
    map<pair<int,int>, vector<int>> edgeFaces;
    for (int fi = 0; fi < (int)faces.size(); fi++) {
        auto &f = faces[fi].v;
        int L = (int)f.size();
        for (int i = 0; i < L; i++) {
            int a = f[i], b = f[(i+1)%L];
            if (a > b) swap(a, b);
            edgeFaces[{a, b}].push_back(fi);
        }
    }
    auto otherInFace = [&](int faceId, int cur, int known) -> int {
        auto &f = faces[faceId].v;
        int L = (int)f.size();
        for (int i = 0; i < L; i++) if (f[i] == cur) {
            int p = f[(i-1+L)%L], q = f[(i+1)%L];
            return p == known ? q : p;
        }
        return -1;
    };
    auto otherFaceOf = [&](int cur, int other, int f) -> int {
        int a = cur, b = other; if (a > b) swap(a, b);
        auto it = edgeFaces.find({a, b});
        if (it == edgeFaces.end()) return -1;
        auto &vec = it->second;
        if (vec.size() != 2) return -1;
        return vec[0] == f ? vec[1] : vec[0];
    };
    vector<pair<int,int>> hhDirected;
    for (auto &kv : edgeFaces) {
        auto &vec = kv.second;
        if (vec.size() == 2 && faces[vec[0]].type == 1 && faces[vec[1]].type == 1) {
            int x = kv.first.first, y = kv.first.second;
            hhDirected.push_back({x, y});
            hhDirected.push_back({y, x});
        }
    }
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n; cin >> n;
        vector<int> lab(n);
        for (int i = 0; i < n; i++) cin >> lab[i];
        bool found = false;
        int ansB = -1, ansW = -1;
        for (auto &st : hhDirected) {
            if (found) break;
            int prev0 = st.first, cur0 = st.second;
            int a = prev0, b = cur0; if (a > b) swap(a, b);
            auto ef = edgeFaces[{a, b}];
            for (int G0 : ef) {
                if (found) break;
                int prev = prev0, cur = cur0, G = G0;
                bool ok = true;
                bool vis[60] = {false};
                vector<pair<int,int>> cutEdges;
                cutEdges.reserve(n);
                for (int i = 0; i < n; i++) {
                    if (cur < 0 || cur >= 60 || vis[cur]) { ok = false; break; }
                    vis[cur] = true;
                    int next, newG;
                    if (lab[i] == 1) {
                        next = otherInFace(G, cur, prev);
                        newG = G;
                    } else if (lab[i] == 2) {
                        int r = otherInFace(G, cur, prev);
                        if (r < 0) { ok = false; break; }
                        int B = otherFaceOf(cur, r, G);
                        if (B < 0) { ok = false; break; }
                        next = otherInFace(B, cur, r);
                        newG = B;
                    } else { ok = false; break; }
                    if (next < 0) { ok = false; break; }
                    cutEdges.push_back({min(cur, next), max(cur, next)});
                    prev = cur; cur = next; G = newG;
                }
                if (!ok) continue;
                if (!(prev == prev0 && cur == cur0 && G == G0)) continue;
                set<pair<int,int>> cut(cutEdges.begin(), cutEdges.end());
                if ((int)cut.size() != n) continue;
                int F = (int)faces.size();
                vector<vector<int>> dual(F);
                for (auto &kv : edgeFaces) {
                    if (cut.count(kv.first)) continue;
                    if (kv.second.size() == 2) {
                        int x = kv.second[0], y = kv.second[1];
                        dual[x].push_back(y); dual[y].push_back(x);
                    }
                }
                vector<int> green(F, 0);
                queue<int> q; q.push(G0); green[G0] = 1;
                while (!q.empty()) {
                    int x = q.front(); q.pop();
                    for (int y : dual[x]) if (!green[y]) { green[y] = 1; q.push(y); }
                }
                int B = 0, W = 0;
                for (int fi = 0; fi < F; fi++) if (green[fi]) {
                    if (faces[fi].type == 0) B++; else W++;
                }
                ansB = B; ansW = W; found = true;
                break;
            }
        }
        if (!found) {
            cout << "0 0 0\n";
        } else {
            cout << (12 - ansB) << ' ' << (20 - ansW) << ' ' << (ansB + ansW) << '\n';
        }
    }
    return 0;
}
