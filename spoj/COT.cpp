#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static long long readLong() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1; } } while (c <= ' ' && c != '-');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x * sign;
}

static vector<int> lc, rc, cnt;
static int nodes = 0;

static int insertNode(int prev, int l, int r, int pos) {
    int cur = ++nodes;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    cnt[cur] = cnt[prev] + 1;
    if (l != r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) lc[cur] = insertNode(lc[prev], l, mid, pos);
        else rc[cur] = insertNode(rc[prev], mid + 1, r, pos);
    }
    return cur;
}

int main() {
    int N = (int)readLong();
    int M = (int)readLong();
    if (N < 0) return 0;
    vector<long long> w(N + 1);
    for (int i = 1; i <= N; i++) w[i] = readLong();
    vector<vector<int> > adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u = (int)readLong(), v = (int)readLong();
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<long long> vals(w.begin() + 1, w.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int K = (int)vals.size();
    vector<int> wpos(N + 1);
    for (int i = 1; i <= N; i++) {
        wpos[i] = (int)(lower_bound(vals.begin(), vals.end(), w[i]) - vals.begin()) + 1;
    }
    // root tree at 1
    vector<int> parent(N + 1, 0), depth(N + 1, 0), order;
    order.reserve(N);
    vector<int> st;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }
    const int LOG = 18;
    vector<array<int, LOG> > up(N + 1);
    for (int v = 0; v <= N; v++) up[v].fill(0);
    for (int v = 1; v <= N; v++) up[v][0] = parent[v];
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= N; v++)
            up[v][k] = up[up[v][k - 1]][k - 1];
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++)
            if (diff & (1 << k)) a = up[a][k];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
        }
        return up[a][0];
    };
    // persistent segment tree
    lc.assign(N * 20 + 5, 0);
    rc.assign(N * 20 + 5, 0);
    cnt.assign(N * 20 + 5, 0);
    nodes = 0;
    vector<int> root(N + 1, 0);
    for (int idx = 0; idx < N; idx++) {
        int v = order[idx];
        root[v] = insertNode(root[parent[v]], 1, K, wpos[v]);
    }
    string out;
    out.reserve((size_t)M * 8);
    for (int qi = 0; qi < M; qi++) {
        int u = (int)readLong(), v = (int)readLong(), k = (int)readLong();
        int l = lca(u, v);
        int pl = parent[l];
        int ru = root[u], rv = root[v], rl = root[l], rpl = root[pl];
        int lo = 1, hi = K;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            int leftCount = cnt[lc[ru]] + cnt[lc[rv]] - cnt[lc[rl]] - cnt[lc[rpl]];
            if (k <= leftCount) {
                ru = lc[ru]; rv = lc[rv]; rl = lc[rl]; rpl = lc[rpl];
                hi = mid;
            } else {
                k -= leftCount;
                ru = rc[ru]; rv = rc[rv]; rl = rc[rl]; rpl = rc[rpl];
                lo = mid + 1;
            }
        }
        out += to_string(vals[lo - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
