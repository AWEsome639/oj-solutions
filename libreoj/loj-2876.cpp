// LibreOJ #2876 "JOISC 2014 Day2" Water Bottle
//
// Problem: H*W grid, '.' passable, '#' wall. P cells contain buildings. For each
// query (S,T) output the minimum bottle size needed to travel from building S to
// building T. Walking over one open-field cell costs 1 litre of water; entering a
// building refills the bottle.
//
// Approach:
//   1) Multi-source 0-1 BFS from all buildings: dist[v] = minimum number of field
//      cells on a walk from any building to v (entering a building costs 0,
//      entering a field costs 1); owner[v] = a building achieving that minimum.
//   2) For every pair of adjacent passable cells u,v with owner[u] != owner[v],
//      add an edge owner[u] -- owner[v] with weight dist[u] + dist[v].
//   3) Sort edges by weight, run Kruskal and build the Kruskal reconstruction tree
//      (KRT). The answer for (S,T) is the weight of LCA(S,T) in the KRT, or -1 if
//      S and T are in different components.
//
// Correctness of the edge weight dist[u] + dist[v]:
//   * A route may refill at every building it visits, so the required capacity is
//     the maximum field-cell count over the segments between consecutive buildings.
//   * Upper bound (every edge is realizable): let A = owner[u], B = owner[v].
//     There is a walk A->u with exactly dist[u] field cells and a walk v->B with
//     exactly dist[v] field cells. Concatenate A->u, the step u->v and v->B.
//     If v is a field, the step entering v adds the cell that dist[v] already
//     counts, so the total is dist[u] + dist[v]. If v is a building, dist[v] = 0
//     and the step u->v costs nothing, so the total is again dist[u] + dist[v].
//     Hence a bottle of size dist[u] + dist[v] suffices for this walk.
//   * Lower bound (an optimal route is represented): take an optimal route with
//     capacity OPT and one of its segments between consecutive buildings, with f
//     field cells (f <= OPT). Walk along it and take the first adjacent pair u,v
//     whose owners differ. Let X,Y be the segment endpoints, g the fields on X->u
//     and h the fields on v->Y; then f = g+h. By minimality dist[u] <= g and
//     dist[v] <= h, so this edge has weight <= f <= OPT. Therefore after Kruskal
//     with all edges of weight <= OPT, S and T are already connected and the KRT
//     LCA weight is <= OPT.
//   * Together: answer <= every feasible capacity and answer >= OPT, hence the
//     answer equals OPT.
//
// Complexity: O(HW + E log E + Q log P) time, E <= 2HW; O(HW + E + P) memory.
// Build: g++ -std=c++14 -O2 -Wall -Wextra

#include <bits/stdc++.h>
using namespace std;

static vector<char> g_in;
static size_t g_pos = 0, g_len = 0;

static void readAllInput() {
    const size_t CHUNK = 1u << 16;
    char buf[CHUNK];
    size_t n;
    while ((n = fread(buf, 1, CHUNK, stdin)) > 0)
        g_in.insert(g_in.end(), buf, buf + n);
    g_len = g_in.size();
}

static inline int nextInt() {
    while (g_pos < g_len && (g_in[g_pos] < '0' || g_in[g_pos] > '9') &&
           g_in[g_pos] != '-')
        ++g_pos;
    bool neg = false;
    if (g_pos < g_len && g_in[g_pos] == '-') {
        neg = true;
        ++g_pos;
    }
    int x = 0;
    while (g_pos < g_len && g_in[g_pos] >= '0' && g_in[g_pos] <= '9') {
        x = x * 10 + (g_in[g_pos] - '0');
        ++g_pos;
    }
    return neg ? -x : x;
}

static inline char nextNonSpace() {
    while (g_pos < g_len && (unsigned char)g_in[g_pos] <= ' ')
        ++g_pos;
    return g_in[g_pos++];
}

int main() {
    readAllInput();

    const int H = nextInt();
    const int W = nextInt();
    const int P = nextInt();
    const int Q = nextInt();
    const int N = H * W;

    vector<char> pass(N);
    for (int i = 0; i < N; ++i) pass[i] = (nextNonSpace() == '.');

    vector<int> bid(N, -1);  // building id 1..P of a cell, -1 if none
    vector<int> bcell(P + 1);  // cell index of building i
    for (int i = 1; i <= P; ++i) {
        int a = nextInt() - 1;
        int b = nextInt() - 1;
        int id = a * W + b;
        bid[id] = i;
        bcell[i] = id;
    }

    const int INF = 0x3f3f3f3f;
    vector<int> dist(N, INF);
    vector<int> owner(N, -1);

    // ---------- 1) multi-source 0-1 BFS ----------
    deque<int> dq;
    for (int i = 1; i <= P; ++i) {
        int id = bcell[i];
        dist[id] = 0;
        owner[id] = i;
        dq.push_back(id);
    }
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        int r = u / W, c = u % W;
        int du = dist[u];
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
            int v = nr * W + nc;
            if (!pass[v]) continue;
            int w = (bid[v] >= 0) ? 0 : 1;
            if (du + w < dist[v]) {
                dist[v] = du + w;
                owner[v] = (bid[v] >= 0) ? bid[v] : owner[u];
                if (w == 0)
                    dq.push_front(v);
                else
                    dq.push_back(v);
            }
        }
    }

    // ---------- 2) edges between adjacent cells with different owners ----------
    // Packed key: high 23 bits = weight, middle 18 bits = endpoint a, low 18
    // bits = endpoint b. Weight <= 2*H*W <= 8e6 < 2^23, building id <= 2e5 < 2^18.
    const int SHIFT = 36;
    const uint64_t MASKB = (1ull << 18) - 1;
    vector<uint64_t> edges;
    edges.reserve((size_t)2 * N);
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            int u = r * W + c;
            if (!pass[u] || owner[u] < 0) continue;
            if (c + 1 < W) {
                int v = u + 1;
                if (pass[v] && owner[v] >= 0 && owner[v] != owner[u]) {
                    uint64_t w = (uint64_t)(dist[u] + dist[v]);
                    edges.push_back((w << SHIFT) |
                                    ((uint64_t)owner[u] << 18) |
                                    (uint64_t)owner[v]);
                }
            }
            if (r + 1 < H) {
                int v = u + W;
                if (pass[v] && owner[v] >= 0 && owner[v] != owner[u]) {
                    uint64_t w = (uint64_t)(dist[u] + dist[v]);
                    edges.push_back((w << SHIFT) |
                                    ((uint64_t)owner[u] << 18) |
                                    (uint64_t)owner[v]);
                }
            }
        }
    }
    sort(edges.begin(), edges.end());

    // ---------- 3) Kruskal + Kruskal reconstruction tree ----------
    vector<int> dsu(P + 1), sz(P + 1, 1), kroot(P + 1);
    for (int i = 0; i <= P; ++i) dsu[i] = i;
    for (int i = 1; i <= P; ++i) kroot[i] = i;

    // Leaves are 1..P, internal nodes start at P+1; at most P-1 internal nodes.
    const int MAXNODE = 2 * P + 2;
    vector<int> lc(MAXNODE, 0), rc(MAXNODE, 0), par(MAXNODE, 0),
        wt(MAXNODE, 0);
    int tot = P;

    // Iterative DSU find with path compression.
    auto findRoot = [&](int x) -> int {
        int r = x;
        while (dsu[r] != r) r = dsu[r];
        while (dsu[x] != x) {
            int nx = dsu[x];
            dsu[x] = r;
            x = nx;
        }
        return r;
    };

    for (size_t ei = 0; ei < edges.size(); ++ei) {
        uint64_t key = edges[ei];
        int w = (int)(key >> SHIFT);
        int a = (int)((key >> 18) & MASKB);
        int b = (int)(key & MASKB);
        int ra = findRoot(a), rb = findRoot(b);
        if (ra == rb) continue;
        if (sz[ra] < sz[rb]) swap(ra, rb);
        ++tot;
        lc[tot] = kroot[ra];
        rc[tot] = kroot[rb];
        wt[tot] = w;
        par[lc[tot]] = tot;
        par[rc[tot]] = tot;
        dsu[rb] = ra;
        sz[ra] += sz[rb];
        kroot[ra] = tot;
        if (tot == 2 * P - 1) break;
    }

    // ---------- LCA preprocessing ----------
    // Every internal node has a larger id than its children, so descending id
    // order computes all depths.
    vector<int> dep(tot + 1, 0);
    for (int id = tot; id > P; --id) {
        dep[lc[id]] = dep[id] + 1;
        dep[rc[id]] = dep[id] + 1;
    }

    int LOG = 1;
    while ((1 << LOG) <= tot) ++LOG;
    vector<vector<int>> up(LOG, vector<int>(tot + 1, 0));
    for (int v = 1; v <= tot; ++v) up[0][v] = par[v];
    for (int k = 1; k < LOG; ++k)
        for (int v = 1; v <= tot; ++v) up[k][v] = up[k - 1][up[k - 1][v]];

    auto lca = [&](int u, int v) -> int {
        if (dep[u] < dep[v]) swap(u, v);
        int d = dep[u] - dep[v];
        for (int k = 0; k < LOG; ++k)
            if ((d >> k) & 1) u = up[k][u];
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; --k)
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        return up[0][u];
    };

    // ---------- queries ----------
    string out;
    out.reserve((size_t)Q * 8);
    for (int qi = 0; qi < Q; ++qi) {
        int s = nextInt();
        int t = nextInt();
        int ans;
        if (s == t) {
            ans = 0;  // problem guarantees S<T; keep the definition anyway
        } else if (findRoot(s) != findRoot(t)) {
            ans = -1;
        } else {
            ans = wt[lca(s, t)];
        }
        out += to_string(ans);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
