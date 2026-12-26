#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll NEG = -(1LL << 60);
static const int MAXN = 100005;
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
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1; } } while (c <= ' ' && c != '-');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x * sign;
}

struct Info {
    ll sum, pref, suff, best;
    bool valid;
};
static Info seg[4 * MAXN];
static ll lazyVal[4 * MAXN];
static bool hasLazy[4 * MAXN];
static int arr[MAXN];

static Info makeNode(ll sum, ll pref, ll suff, ll best) {
    Info x; x.sum = sum; x.pref = pref; x.suff = suff; x.best = best; x.valid = true; return x;
}
static Info combine(const Info& A, const Info& B) {
    if (!A.valid) return B;
    if (!B.valid) return A;
    Info C;
    C.valid = true;
    C.sum = A.sum + B.sum;
    C.pref = max(A.pref, A.sum + B.pref);
    C.suff = max(B.suff, B.sum + A.suff);
    C.best = max(max(A.best, B.best), A.suff + B.pref);
    return C;
}
static Info reverseInfo(Info A) { swap(A.pref, A.suff); return A; }

static void build(int node, int l, int r) {
    hasLazy[node] = false;
    if (l == r) {
        seg[node] = makeNode(arr[l], arr[l], arr[l], arr[l]);
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    seg[node] = combine(seg[node << 1], seg[node << 1 | 1]);
}
static void applyAssign(int node, int l, int r, ll c) {
    ll len = r - l + 1;
    ll s = c * len;
    if (c >= 0) seg[node] = makeNode(s, s, s, s);
    else seg[node] = makeNode(s, c, c, c);
    lazyVal[node] = c;
    hasLazy[node] = true;
}
static void pushDown(int node, int l, int r) {
    if (!hasLazy[node] || l == r) return;
    int mid = (l + r) >> 1;
    applyAssign(node << 1, l, mid, lazyVal[node]);
    applyAssign(node << 1 | 1, mid + 1, r, lazyVal[node]);
    hasLazy[node] = false;
}
static void update(int node, int l, int r, int ql, int qr, ll c) {
    if (ql <= l && r <= qr) { applyAssign(node, l, r, c); return; }
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr, c);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, c);
    seg[node] = combine(seg[node << 1], seg[node << 1 | 1]);
}
static Info querySeg(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) { Info inv; inv.valid = false; return inv; }
    if (ql <= l && r <= qr) return seg[node];
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    Info L = querySeg(node << 1, l, mid, ql, qr);
    Info R = querySeg(node << 1 | 1, mid + 1, r, ql, qr);
    return combine(L, R);
}

static vector<int> adj[MAXN];
static int parent_[MAXN], depth_[MAXN], heavy_[MAXN], sz_[MAXN], head_[MAXN], pos_[MAXN];
static int baseArr[MAXN];
static int N;

static void pathAssign(int a, int b, ll c) {
    while (head_[a] != head_[b]) {
        if (depth_[head_[a]] < depth_[head_[b]]) swap(a, b);
        update(1, 1, N, pos_[head_[a]], pos_[a], c);
        a = parent_[head_[a]];
    }
    if (depth_[a] > depth_[b]) swap(a, b);
    update(1, 1, N, pos_[a], pos_[b], c);
}
static ll pathQuery(int a, int b) {
    Info left; left.valid = false;
    Info right; right.valid = false;
    while (head_[a] != head_[b]) {
        if (depth_[head_[a]] >= depth_[head_[b]]) {
            Info s = querySeg(1, 1, N, pos_[head_[a]], pos_[a]);
            s = reverseInfo(s);
            left = combine(left, s);
            a = parent_[head_[a]];
        } else {
            Info s = querySeg(1, 1, N, pos_[head_[b]], pos_[b]);
            right = combine(s, right);
            b = parent_[head_[b]];
        }
    }
    if (depth_[a] >= depth_[b]) {
        Info s = querySeg(1, 1, N, pos_[b], pos_[a]);
        s = reverseInfo(s);
        left = combine(left, s);
    } else {
        Info s = querySeg(1, 1, N, pos_[a], pos_[b]);
        right = combine(s, right);
    }
    Info total = combine(left, right);
    return max(0LL, total.best);
}

int main() {
    N = readInt();
    if (N < 0) return 0;
    for (int i = 1; i <= N; i++) arr[i] = readInt();
    for (int i = 1; i <= N; i++) adj[i].clear();
    for (int i = 0; i < N - 1; i++) {
        int u = readInt(), v = readInt();
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // iterative DFS for parent/depth/order
    vector<int> order;
    order.reserve(N);
    vector<int> st;
    st.push_back(1);
    parent_[1] = 0;
    depth_[1] = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (v == parent_[u]) continue;
            parent_[v] = u;
            depth_[v] = depth_[u] + 1;
            st.push_back(v);
        }
    }
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        sz_[u] = 1;
        heavy_[u] = -1;
        int bestSize = 0;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (parent_[v] != u) continue;
            sz_[u] += sz_[v];
            if (sz_[v] > bestSize) { bestSize = sz_[v]; heavy_[u] = v; }
        }
    }
    int timer = 0;
    vector<pair<int, int> > chains;
    chains.push_back(make_pair(1, 1));
    while (!chains.empty()) {
        pair<int, int> cur = chains.back();
        chains.pop_back();
        int start = cur.first, h = cur.second;
        for (int v = start; v != -1; v = heavy_[v]) {
            head_[v] = h;
            pos_[v] = ++timer;
            baseArr[timer] = arr[v];
            for (size_t k = 0; k < adj[v].size(); k++) {
                int w = adj[v][k];
                if (parent_[w] == v && w != heavy_[v]) chains.push_back(make_pair(w, w));
            }
        }
    }
    for (int i = 1; i <= N; i++) arr[i] = baseArr[i];
    build(1, 1, N);
    int Q = readInt();
    string out;
    out.reserve(1 << 20);
    for (int qi = 0; qi < Q; qi++) {
        int type = readInt();
        int a = readInt(), b = readInt();
        if (type == 1) {
            ll ans = pathQuery(a, b);
            out += to_string(ans);
            out.push_back('\n');
        } else {
            int c = readInt();
            pathAssign(a, b, c);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
