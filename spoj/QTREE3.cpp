#include <bits/stdc++.h>
using namespace std;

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

static int segN;
static vector<int> seg;
static void segToggle(int p) {
    p += segN;
    seg[p] ^= 1;
    for (p >>= 1; p; p >>= 1) seg[p] = seg[p << 1] + seg[p << 1 | 1];
}
static int findFirst(int node, int nl, int nr, int ql, int qr) {
    if (qr < nl || nr < ql || seg[node] == 0) return -1;
    if (nl == nr) return nl;
    int mid = (nl + nr) >> 1;
    int res = findFirst(node << 1, nl, mid, ql, qr);
    if (res != -1) return res;
    return findFirst(node << 1 | 1, mid + 1, nr, ql, qr);
}

int main() {
    int N = readInt();
    int Q = readInt();
    if (N < 0) return 0;
    vector<vector<int> > adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int a = readInt(), b = readInt();
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> parent(N + 1, 0), depth(N + 1, 0), sz(N + 1, 0), heavy(N + 1, -1);
    vector<int> order;
    order.reserve(N);
    vector<int> st;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        sz[u] = 1;
        int bestSize = 0;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (parent[v] != u) continue;
            sz[u] += sz[v];
            if (sz[v] > bestSize) { bestSize = sz[v]; heavy[u] = v; }
        }
    }
    vector<int> head(N + 1), pos(N + 1), nodeAt(N);
    int timer = 0;
    vector<pair<int, int> > chains;
    chains.push_back(make_pair(1, 1));
    while (!chains.empty()) {
        pair<int, int> cur = chains.back();
        chains.pop_back();
        int start = cur.first, h = cur.second;
        for (int v = start; v != -1; v = heavy[v]) {
            head[v] = h;
            pos[v] = timer;
            nodeAt[timer] = v;
            timer++;
            for (size_t k = 0; k < adj[v].size(); k++) {
                int w = adj[v][k];
                if (parent[w] == v && w != heavy[v]) chains.push_back(make_pair(w, w));
            }
        }
    }
    segN = 1;
    while (segN < N) segN <<= 1;
    seg.assign(2 * segN, 0);
    string out;
    out.reserve((size_t)Q * 7);
    vector<pair<int, int> > segs;
    for (int qi = 0; qi < Q; qi++) {
        int type = readInt();
        int x = readInt();
        if (type == 0) {
            segToggle(pos[x]);
        } else {
            int v = x;
            segs.clear();
            int a = v;
            while (head[a] != head[1]) {
                segs.push_back(make_pair(pos[head[a]], pos[a]));
                a = parent[head[a]];
            }
            segs.push_back(make_pair(pos[1], pos[a]));
            int ans = -1;
            for (int i = (int)segs.size() - 1; i >= 0; i--) {
                int idx = findFirst(1, 0, segN - 1, segs[i].first, segs[i].second);
                if (idx != -1 && idx < N) { ans = nodeAt[idx]; break; }
            }
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
