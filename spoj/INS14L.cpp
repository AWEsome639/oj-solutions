#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
struct SegTree {
    int n;
    vector<long long> sum, sumDepth, lazyA, lazyB;
    const vector<int> *dep;
    SegTree(const vector<int> &d) : dep(&d) {
        n = (int)d.size();
        sum.assign(4 * n + 4, 0);
        sumDepth.assign(4 * n + 4, 0);
        lazyA.assign(4 * n + 4, 0);
        lazyB.assign(4 * n + 4, 0);
        build(1, 0, n - 1);
    }
    void build(int node, int l, int r) {
        if (l == r) { sumDepth[node] = (*dep)[l]; return; }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid);
        build(node << 1 | 1, mid + 1, r);
        sumDepth[node] = (sumDepth[node << 1] + sumDepth[node << 1 | 1]) % MOD;
    }
    void apply(int node, int l, int r, long long a, long long b) {
        long long len = r - l + 1;
        sum[node] = (sum[node] + a * len + b * sumDepth[node]) % MOD;
        lazyA[node] = (lazyA[node] + a) % MOD;
        lazyB[node] = (lazyB[node] + b) % MOD;
    }
    void push(int node, int l, int r) {
        if (lazyA[node] || lazyB[node]) {
            int mid = (l + r) >> 1;
            apply(node << 1, l, mid, lazyA[node], lazyB[node]);
            apply(node << 1 | 1, mid + 1, r, lazyA[node], lazyB[node]);
            lazyA[node] = lazyB[node] = 0;
        }
    }
    void add(int ql, int qr, long long a, long long b) { add(1, 0, n - 1, ql, qr, a, b); }
    void add(int node, int l, int r, int ql, int qr, long long a, long long b) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(node, l, r, a, b); return; }
        push(node, l, r);
        int mid = (l + r) >> 1;
        add(node << 1, l, mid, ql, qr, a, b);
        add(node << 1 | 1, mid + 1, r, ql, qr, a, b);
        sum[node] = (sum[node << 1] + sum[node << 1 | 1]) % MOD;
    }
    long long query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[node];
        push(node, l, r);
        int mid = (l + r) >> 1;
        return (query(node << 1, l, mid, ql, qr) + query(node << 1 | 1, mid + 1, r, ql, qr)) % MOD;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> children(N + 1);
    for (int i = 2; i <= N; ++i) {
        int p; cin >> p;
        children[p].push_back(i);
    }
    vector<int> depth(N + 1, 0), tin(N + 1), sz(N + 1, 1), eulerDepth(N);
    vector<int> order;
    order.reserve(N);
    vector<int> st;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        tin[u] = (int)order.size();
        order.push_back(u);
        eulerDepth[tin[u]] = depth[u];
        for (int i = (int)children[u].size() - 1; i >= 0; --i) {
            int v = children[u][i];
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }
    for (int i = N - 1; i > 0; --i) {
        int u = order[i];
        // parent not stored; compute via tin? store parent during DFS
    }
    vector<int> parent(N + 1, 0);
    for (int u = 1; u <= N; ++u) for (int v : children[u]) parent[v] = u;
    for (int i = N - 1; i >= 1; --i) {
        int u = order[i];
        int p = parent[u];
        if (p) sz[p] += sz[u];
    }
    SegTree seg(eulerDepth);
    int M;
    cin >> M;
    while (M--) {
        int type;
        cin >> type;
        if (type == 1) {
            int U; long long X, K;
            cin >> U >> X >> K;
            long long a = (X % MOD - (long long)depth[U] * (K % MOD)) % MOD;
            if (a < 0) a += MOD;
            long long b = K % MOD;
            seg.add(tin[U], tin[U] + sz[U] - 1, a, b);
        } else {
            int U;
            cin >> U;
            cout << seg.query(tin[U], tin[U] + sz[U] - 1) << '\n';
        }
    }
    return 0;
}
