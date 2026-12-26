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

struct Query { int l, r, extra, id, block; };
static int N, M;
static vector<int> euler, tin, tout, parent_, depth_;
static int up[17][40005];
static vector<int> rankOf;
static int cntVal[40005];
static char active_[40005];
static int curDistinct = 0;

static void toggleNode(int pos) {
    int u = euler[pos];
    int c = rankOf[u];
    if (active_[u]) {
        active_[u] = 0;
        cntVal[c]--;
        if (cntVal[c] == 0) curDistinct--;
    } else {
        active_[u] = 1;
        cntVal[c]++;
        if (cntVal[c] == 1) curDistinct++;
    }
}

int main() {
    N = (int)readLong();
    M = (int)readLong();
    if (N < 0) return 0;
    vector<long long> w(N + 1);
    for (int i = 1; i <= N; i++) w[i] = readLong();
    vector<vector<int> > adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u = (int)readLong(), v = (int)readLong();
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // compress weights
    vector<long long> vals(w.begin() + 1, w.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    rankOf.assign(N + 1, 0);
    for (int i = 1; i <= N; i++)
        rankOf[i] = (int)(lower_bound(vals.begin(), vals.end(), w[i]) - vals.begin()) + 1;
    // iterative DFS for Euler tour (entry and exit)
    euler.assign(2 * N + 2, 0);
    tin.assign(N + 1, 0);
    tout.assign(N + 1, 0);
    parent_.assign(N + 1, 0);
    depth_.assign(N + 1, 0);
    vector<int> iter(N + 1, 0);
    vector<int> st;
    int timer = 0;
    st.push_back(1);
    parent_[1] = 0;
    depth_[1] = 0;
    tin[1] = ++timer;
    euler[timer] = 1;
    while (!st.empty()) {
        int u = st.back();
        if (iter[u] < (int)adj[u].size()) {
            int v = adj[u][iter[u]++];
            if (v == parent_[u]) continue;
            parent_[v] = u;
            depth_[v] = depth_[u] + 1;
            tin[v] = ++timer;
            euler[timer] = v;
            st.push_back(v);
        } else {
            tout[u] = ++timer;
            euler[timer] = u;
            st.pop_back();
        }
    }
    for (int v = 0; v <= N; v++)
        for (int k = 0; k < 17; k++) up[k][v] = 0;
    for (int v = 1; v <= N; v++) up[0][v] = parent_[v];
    for (int k = 1; k < 17; k++)
        for (int v = 1; v <= N; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    auto lca = [&](int a, int b) {
        if (depth_[a] < depth_[b]) swap(a, b);
        int diff = depth_[a] - depth_[b];
        for (int k = 0; k < 17; k++)
            if (diff & (1 << k)) a = up[k][a];
        if (a == b) return a;
        for (int k = 16; k >= 0; k--)
            if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
        return up[0][a];
    };
    int B = max(1, (int)((2 * N) / max(1.0, sqrt((double)max(1, M)))));
    vector<Query> qs(M);
    for (int i = 0; i < M; i++) {
        int u = (int)readLong(), v = (int)readLong();
        int l = lca(u, v);
        int L, R, extra = 0;
        if (l == u) {
            L = tin[u]; R = tin[v];
        } else if (l == v) {
            L = tin[v]; R = tin[u];
        } else {
            if (tin[u] > tin[v]) swap(u, v);
            L = tout[u]; R = tin[v]; extra = l;
        }
        if (L > R) swap(L, R);
        qs[i] = {L, R, extra, i, (L - 1) / B};
    }
    sort(qs.begin(), qs.end(), [](const Query& a, const Query& b) {
        if (a.block != b.block) return a.block < b.block;
        if (a.block & 1) return a.r > b.r;
        return a.r < b.r;
    });
    vector<int> ans(M, 0);
    int curL = 1, curR = 0;
    for (int qi = 0; qi < M; qi++) {
        const Query& q = qs[qi];
        while (curL > q.l) toggleNode(--curL);
        while (curR < q.r) toggleNode(++curR);
        while (curL < q.l) toggleNode(curL++);
        while (curR > q.r) toggleNode(curR--);
        int res = curDistinct;
        if (q.extra) {
            int c = rankOf[q.extra];
            if (cntVal[c] == 0) res++;
        }
        ans[q.id] = res;
    }
    string out;
    out.reserve((size_t)M * 7);
    for (int i = 0; i < M; i++) {
        out += to_string(ans[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
