#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static int readInt() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1; } } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}
static char readCmdFirst() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; } } while (c <= ' ');
    char first = c;
    while (c > ' ') {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return first;
}

static vector<int> dsuP, dsuSz;
static int dsuFind(int x) {
    while (dsuP[x] != x) { dsuP[x] = dsuP[dsuP[x]]; x = dsuP[x]; }
    return x;
}
static bool dsuUnion(int a, int b) {
    int ra = dsuFind(a), rb = dsuFind(b);
    if (ra == rb) return false;
    if (dsuSz[ra] < dsuSz[rb]) swap(ra, rb);
    dsuP[rb] = ra;
    dsuSz[ra] += dsuSz[rb];
    return true;
}
static void dsuInit(int n) {
    dsuP.resize(n + 1);
    dsuSz.assign(n + 1, 1);
    for (int i = 1; i <= n; i++) dsuP[i] = i;
}

struct Cmd { int type, a, b; }; // 0 bridge, 1 penguins, 2 excursion

int main() {
    int N = readInt();
    if (N < 0) return 0;
    vector<ll> w(N + 1);
    for (int i = 1; i <= N; i++) w[i] = readInt();
    int Q = readInt();
    vector<Cmd> cmds(Q);
    vector<char> bridgeOk(Q, 0);
    dsuInit(N);
    vector<pair<int, int> > forestEdges;
    for (int i = 0; i < Q; i++) {
        char c = readCmdFirst();
        int a = readInt(), b = readInt();
        if (c == 'b') {
            cmds[i] = {0, a, b};
            if (dsuUnion(a, b)) {
                bridgeOk[i] = 1;
                forestEdges.push_back(make_pair(a, b));
            }
        } else if (c == 'p') {
            cmds[i] = {1, a, b};
        } else {
            cmds[i] = {2, a, b};
        }
    }
    // build final forest and HLD
    vector<vector<int> > adj(N + 1);
    for (size_t i = 0; i < forestEdges.size(); i++) {
        int u = forestEdges[i].first, v = forestEdges[i].second;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(N + 1, -1), depth(N + 1, 0), sz(N + 1, 0), heavy(N + 1, -1);
    vector<int> order;
    order.reserve(N);
    vector<int> st;
    for (int root = 1; root <= N; root++) {
        if (parent[root] != -1) continue;
        parent[root] = 0;
        depth[root] = 0;
        st.push_back(root);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (size_t k = 0; k < adj[u].size(); k++) {
                int v = adj[u][k];
                if (v == parent[u] || parent[v] != -1) continue;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                st.push_back(v);
            }
        }
    }
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        sz[u] = 1;
        heavy[u] = -1;
        int best = 0;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (parent[v] != u) continue;
            sz[u] += sz[v];
            if (sz[v] > best) { best = sz[v]; heavy[u] = v; }
        }
    }
    vector<int> head(N + 1), pos(N + 1);
    int timer = 0;
    vector<pair<int, int> > chains;
    for (int root = 1; root <= N; root++) {
        if (parent[root] != 0) continue;
        chains.push_back(make_pair(root, root));
    }
    while (!chains.empty()) {
        pair<int, int> cur = chains.back();
        chains.pop_back();
        int start = cur.first, h = cur.second;
        for (int v = start; v != -1; v = heavy[v]) {
            head[v] = h;
            pos[v] = ++timer;
            for (size_t k = 0; k < adj[v].size(); k++) {
                int wn = adj[v][k];
                if (parent[wn] == v && wn != heavy[v]) chains.push_back(make_pair(wn, wn));
            }
        }
    }
    // Fenwick for point values (1..N positions)
    vector<ll> bit(N + 2, 0);
    auto bitAdd = [&](int idx, ll delta) {
        for (int i = idx; i <= N; i += i & -i) bit[i] += delta;
    };
    auto bitSum = [&](int idx) {
        ll s = 0;
        for (int i = idx; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    auto rangeSum = [&](int l, int r) { if (l > r) return 0LL; return bitSum(r) - bitSum(l - 1); };
    vector<ll> cur = w;
    for (int v = 1; v <= N; v++) bitAdd(pos[v], cur[v]);
    auto pathSum = [&](int u, int v) {
        ll res = 0;
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            res += rangeSum(pos[head[u]], pos[u]);
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) swap(u, v);
        res += rangeSum(pos[u], pos[v]);
        return res;
    };
    // replay
    dsuInit(N);
    string out;
    out.reserve((size_t)Q * 8);
    for (int i = 0; i < Q; i++) {
        const Cmd& c = cmds[i];
        if (c.type == 0) {
            if (bridgeOk[i]) {
                dsuUnion(c.a, c.b);
                out += "yes\n";
            } else {
                out += "no\n";
            }
        } else if (c.type == 1) {
            ll delta = (ll)c.b - cur[c.a];
            cur[c.a] = c.b;
            bitAdd(pos[c.a], delta);
        } else {
            if (dsuFind(c.a) != dsuFind(c.b)) {
                out += "impossible\n";
            } else {
                out += to_string(pathSum(c.a, c.b));
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
