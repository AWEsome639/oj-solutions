#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int N, M;
long long initVal[MAXN];
vector<int> adj[MAXN];

int parent[MAXN], depth[MAXN], heavy[MAXN], head[MAXN], pos[MAXN], sz[MAXN];
int curPos = 0;
long long baseArr[MAXN];

struct SegTree {
    int n;
    vector<long long> sum, lazy;
    SegTree(int _n) : n(_n), sum(4 * _n + 5, 0), lazy(4 * _n + 5, 0) {}
    void build(int node, int l, int r, long long arr[]) {
        if (l == r) {
            sum[node] = arr[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, arr);
        build(node << 1 | 1, mid + 1, r, arr);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
    }
    void push(int node, int l, int r) {
        if (lazy[node] != 0) {
            int mid = (l + r) >> 1;
            sum[node << 1] += lazy[node] * (mid - l + 1);
            sum[node << 1 | 1] += lazy[node] * (r - mid);
            lazy[node << 1] += lazy[node];
            lazy[node << 1 | 1] += lazy[node];
            lazy[node] = 0;
        }
    }
    void update(int node, int l, int r, int ql, int qr, long long val) {
        if (ql <= l && r <= qr) {
            sum[node] += val * (r - l + 1);
            lazy[node] += val;
            return;
        }
        push(node, l, r);
        int mid = (l + r) >> 1;
        if (ql <= mid) update(node << 1, l, mid, ql, qr, val);
        if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, val);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
    }
    long long query(int node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return sum[node];
        push(node, l, r);
        int mid = (l + r) >> 1;
        long long res = 0;
        if (ql <= mid) res += query(node << 1, l, mid, ql, qr);
        if (qr > mid) res += query(node << 1 | 1, mid + 1, r, ql, qr);
        return res;
    }
};

// iterative DFS to compute parent, depth, size, heavy child
void dfs1(int root) {
    vector<int> order;
    stack<int> st;
    st.push(root);
    parent[root] = 0;
    depth[root] = 0;
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v != parent[u]) {
                parent[v] = u;
                depth[v] = depth[u] + 1;
                st.push(v);
            }
        }
    }
    // process in reverse order to compute sizes
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        int maxSz = 0;
        heavy[u] = -1;
        for (int v : adj[u]) {
            if (v != parent[u]) {
                sz[u] += sz[v];
                if (sz[v] > maxSz) {
                    maxSz = sz[v];
                    heavy[u] = v;
                }
            }
        }
    }
}

// iterative HLD decomposition
void decompose(int root) {
    stack<pair<int, int>> st; // (node, head)
    st.push({root, root});
    while (!st.empty()) {
        auto p = st.top();
        st.pop();
        int u = p.first, h = p.second;
        // traverse heavy path
        for (int v = u; v != -1; v = heavy[v]) {
            head[v] = h;
            pos[v] = ++curPos;
            baseArr[curPos] = initVal[v];
            // push light children to stack
            for (int c : adj[v]) {
                if (c != parent[v] && c != heavy[v]) {
                    st.push({c, c});
                }
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    for (int i = 1; i <= N; ++i) cin >> initVal[i];
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs1(1);
    decompose(1);

    SegTree seg(N);
    seg.build(1, 1, N, baseArr);

    while (M--) {
        int op;
        cin >> op;
        if (op == 1) {
            int x;
            long long a;
            cin >> x >> a;
            seg.update(1, 1, N, pos[x], pos[x], a);
        } else if (op == 2) {
            int x;
            long long a;
            cin >> x >> a;
            // subtree of x is contiguous in HLD order? Actually not necessarily.
            // But we can use subtree range: [pos[x], pos[x] + sz[x] - 1] because HLD order is DFS order.
            // In our decompose, we assign positions in DFS order (heavy first), so subtree is contiguous.
            seg.update(1, 1, N, pos[x], pos[x] + sz[x] - 1, a);
        } else {
            int x;
            cin >> x;
            long long ans = 0;
            while (head[x] != 1) {
                ans += seg.query(1, 1, N, pos[head[x]], pos[x]);
                x = parent[head[x]];
            }
            ans += seg.query(1, 1, N, pos[1], pos[x]);
            cout << ans << '\n';
        }
    }

    return 0;
}
