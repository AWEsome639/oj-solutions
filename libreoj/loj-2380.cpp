#include <bits/stdc++.h>
using namespace std;

// LOJ 2380 / HNOI2013 "消毒" (Disinfection)
// 3D grid a*b*c <= 5000, D<=3 test cases.  Marked unit cells need disinfection.
// One operation chooses an x*y*z box and costs min(x,y,z).
//
// Reduction:
// 1) Any box with all sides >= 2 and min side = k costs k.  Splitting it into
//    k slabs of thickness 1 along a shortest side gives k planar boxes, each
//    with min side 1 hence cost 1, total k, covering exactly the same cells.
//    So an optimal solution uses only planar boxes (one side = 1), each cost 1.
// 2) A planar box lies inside some coordinate plane x=i, y=j or z=k.  Since
//    covering extra (unmarked) cells is allowed at no extra cost, replace each
//    planar box by the whole coordinate plane; still cost 1.  Thus the task is
//    minimum number of coordinate planes (among a+b+c possible) covering all
//    marked cells.
// 3) Rotate axes so that A = min(a,b,c) <= 17 (as A^3 <= a*b*c <= 5000).
//    Enumerate the subset M of x-planes (layers 0..A-1) chosen.  Its cost is
//    popcount(M).  Remaining marked cells not in chosen x-layers must be
//    covered by y-planes and z-planes.  Build bipartite graph between y and z:
//    edge (y,z) exists iff some remaining marked cell shares this (y,z) pair.
//    Choosing y/z planes covering all remaining cells is exactly a vertex cover
//    of this bipartite graph; by Konig's theorem its minimum size equals the
//    maximum bipartite matching.  Hence:
//        answer = min_M ( popcount(M) + maxMatching(G_remaining) ).
// Complexity: 2^A * O(edges + matching) with A<=17 and edges<=b*c<=5000/A;
// small enough for D<=3.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int D;
    if (!(cin >> D)) return 0;
    while (D--) {
        int dims[3];
        cin >> dims[0] >> dims[1] >> dims[2];
        struct Cell { int x, y, z; };
        vector<Cell> cells;
        for (int i = 0; i < dims[0]; ++i)
            for (int j = 0; j < dims[1]; ++j)
                for (int k = 0; k < dims[2]; ++k) {
                    int v;
                    cin >> v;
                    if (v) cells.push_back({i, j, k});
                }
        // permute axes so axis 0 is smallest dimension
        int perm[3] = {0, 1, 2};
        sort(perm, perm + 3, [&](int p, int q) { return dims[p] < dims[q]; });
        int A = dims[perm[0]], B = dims[perm[1]], C = dims[perm[2]];
        vector<array<int,3>> pts;
        vector<int> ys, zs;
        pts.reserve(cells.size());
        for (auto &c : cells) {
            int coords[3] = {c.x, c.y, c.z};
            int x = coords[perm[0]], y = coords[perm[1]], z = coords[perm[2]];
            pts.push_back({x, y, z});
            ys.push_back(y);
            zs.push_back(z);
        }
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        sort(zs.begin(), zs.end()); zs.erase(unique(zs.begin(), zs.end()), zs.end());
        int ny = (int)ys.size(), nz = (int)zs.size();
        if (pts.empty()) { cout << 0 << "\n"; continue; }
        // For each compressed (y,z), record bitmask of x layers containing a marked cell.
        vector<vector<unsigned int>> layerMask(ny, vector<unsigned int>(nz, 0));
        for (auto &p : pts) {
            int yi = lower_bound(ys.begin(), ys.end(), p[1]) - ys.begin();
            int zi = lower_bound(zs.begin(), zs.end(), p[2]) - zs.begin();
            layerMask[yi][zi] |= (1u << p[0]);
        }
        struct E { int y, z; unsigned int mask; };
        vector<E> edges;
        for (int y = 0; y < ny; ++y)
            for (int z = 0; z < nz; ++z)
                if (layerMask[y][z]) edges.push_back({y, z, layerMask[y][z]});
        int ans = A; // choose all x-layers
        unsigned int full = (1u << A) - 1u;
        vector<vector<int>> adj(ny);
        vector<int> matchZ(nz, -1), vis(nz, 0);
        int visToken = 0;
        function<bool(int)> dfs = [&](int y) -> bool {
            for (int z : adj[y]) {
                if (vis[z] == visToken) continue;
                vis[z] = visToken;
                if (matchZ[z] == -1 || dfs(matchZ[z])) {
                    matchZ[z] = y;
                    return true;
                }
            }
            return false;
        };
        for (unsigned int M = 0; M <= full; ++M) {
            int cost = __builtin_popcount(M);
            if (cost >= ans) continue;
            unsigned int rem = full ^ M;
            for (int y = 0; y < ny; ++y) adj[y].clear();
            for (const E &e : edges) {
                if (e.mask & rem) adj[e.y].push_back(e.z);
            }
            fill(matchZ.begin(), matchZ.end(), -1);
            int matching = 0;
            bool pruned = false;
            for (int y = 0; y < ny; ++y) {
                if (adj[y].empty()) continue;
                ++visToken;
                if (dfs(y)) {
                    ++matching;
                    if (cost + matching >= ans) { pruned = true; break; }
                }
            }
            if (!pruned && cost + matching < ans) ans = cost + matching;
        }
        cout << ans << "\n";
    }
    return 0;
}
