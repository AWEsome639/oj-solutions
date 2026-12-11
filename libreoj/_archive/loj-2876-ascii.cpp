// LibreOJ #2876 JOISC 2014 Day2
// JOISC 2014 Day2 T1
//
// H*W '.' '#' P Q
//        1
//
//
//   1)  0-1 BFSdist
//       0 1 owner =
//   2)  u,v  owner(u) != owner(v)
//      owner(u) -- owner(v)  = dist[u] + dist[v]
//   3)  Kruskal Kruskal  (S,T)
//       ST  LCA  -1
//
//  dist[u]+dist[v]
//   *  =
//
//   *  A=owner(u)B=owner(v) A  u
//      dist[u] B  v  dist[v]
//     Au uvvB
//       - v uv  v  dist[v]  v
//          = dist[u] + dist[v]
//       - v dist[v]=0 dist[u]+dist[v]
//      dist[u]+dist[v]  A  B
//   *  OPT
//      f <= OPT
//      owner  u,v X  Y Xu  g
//      vY  h  f = g+h dist  dist[u] <= gdist[v] <= h
//      dist[u]+dist[v] <= f <= OPT <= OPT  Kruskal
//     S  T  S,T  LCA  <= OPT
//   *  <=  >= OPT = OPT
//
// O(HW + E log E + Q log P)E <= 2HW O(HW + E + P)
// g++ -std=c++14 -O2 -Wall -Wextra ASCII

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
    if (H <= 0 || W <= 0 || P <= 0) {
        //  H,W>=1, P>=2 clamp
        return 0;
    }

    vector<char> pass(N);
    for (int i = 0; i < N; ++i) pass[i] = (nextNonSpace() == '.');

    vector<int> bid(N, -1);      //  1..P -1
    vector<int> bcell(P + 1);    //  i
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

    // ---------- 1)  0-1 BFS ----------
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

    // ---------- 2)  owner  ----------
    // key  23  18  a 18  b
    //  <= 2*H*W <= 8e6 < 2^23 <= 2e5 < 2^18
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

    // ---------- 3) Kruskal + Kruskal  ----------
    vector<int> dsu(P + 1), sz(P + 1, 1), kroot(P + 1);
    for (int i = 0; i <= P; ++i) dsu[i] = i;
    for (int i = 1; i <= P; ++i) kroot[i] = i;

    //  1..P P+1  P-1
    const int MAXNODE = 2 * P + 2;
    vector<int> lc(MAXNODE, 0), rc(MAXNODE, 0), par(MAXNODE, 0),
        wt(MAXNODE, 0);
    int tot = P;

    //  find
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

    // ---------- LCA  ----------
    //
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

    // ----------  ----------
    string out;
    out.reserve((size_t)Q * 8);
    for (int qi = 0; qi < Q; ++qi) {
        int s = nextInt();
        int t = nextInt();
        int ans;
        if (s == t) {
            ans = 0;  //  S<T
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
