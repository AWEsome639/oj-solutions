#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 10005;
static vector<pair<int, int> > adj[MAXN];
static int parent_[MAXN], depth_[MAXN], heavy_[MAXN], sz_[MAXN];
static int head_[MAXN], pos_[MAXN], timer_;
static int edgeChild[MAXN];
static int edgeW[MAXN];
static int base_[MAXN];

static vector<int> seg;
static int segN;

static void segInit(int n) {
    segN = 1;
    while (segN < n) segN <<= 1;
    seg.assign(2 * segN, 0);
}
static void segUpdate(int p, int v) {
    p += segN;
    seg[p] = v;
    for (p >>= 1; p; p >>= 1) seg[p] = max(seg[p << 1], seg[p << 1 | 1]);
}
static int segQuery(int l, int r) {
    if (l > r) return 0;
    int res = 0;
    l += segN; r += segN;
    while (l <= r) {
        if (l & 1) res = max(res, seg[l++]);
        if (!(r & 1)) res = max(res, seg[r--]);
        l >>= 1; r >>= 1;
    }
    return res;
}

static void decompose(int u, int h) {
    head_[u] = h;
    pos_[u] = timer_++;
    if (heavy_[u] != -1) decompose(heavy_[u], h);
    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i].first;
        if (v == parent_[u] || v == heavy_[u]) continue;
        decompose(v, v);
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        for (int i = 0; i <= N; i++) { adj[i].clear(); parent_[i] = 0; depth_[i] = 0; heavy_[i] = -1; sz_[i] = 0; }
        for (int i = 1; i <= N - 1; i++) {
            int a, b, c;
            scanf("%d %d %d", &a, &b, &c);
            adj[a].push_back(make_pair(b, i));
            adj[b].push_back(make_pair(a, i));
            edgeW[i] = c;
        }
        // iterative DFS from root 1 to compute parent, depth and order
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
                int v = adj[u][i].first;
                int id = adj[u][i].second;
                if (v == parent_[u]) continue;
                parent_[v] = u;
                depth_[v] = depth_[u] + 1;
                edgeChild[id] = v;
                st.push_back(v);
            }
        }
        // compute sizes and heavy child bottom-up
        for (int idx = N - 1; idx >= 0; idx--) {
            int u = order[idx];
            sz_[u] = 1;
            int bestSize = 0;
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                if (v == parent_[u]) continue;
                sz_[u] += sz_[v];
                if (sz_[v] > bestSize) { bestSize = sz_[v]; heavy_[u] = v; }
            }
            base_[u] = 0;
        }
        // assign edge weights to child nodes
        for (int i = 1; i <= N - 1; i++) base_[edgeChild[i]] = edgeW[i];
        timer_ = 0;
        decompose(1, 1);
        segInit(N);
        for (int u = 1; u <= N; u++) segUpdate(pos_[u], base_[u]);
        char cmd[16];
        while (scanf("%s", cmd) == 1) {
            if (cmd[0] == 'D') break;
            if (cmd[0] == 'C') {
                int i, ti;
                scanf("%d %d", &i, &ti);
                segUpdate(pos_[edgeChild[i]], ti);
            } else {
                int a, b;
                scanf("%d %d", &a, &b);
                int res = 0;
                while (head_[a] != head_[b]) {
                    if (depth_[head_[a]] < depth_[head_[b]]) swap(a, b);
                    res = max(res, segQuery(pos_[head_[a]], pos_[a]));
                    a = parent_[head_[a]];
                }
                if (depth_[a] > depth_[b]) swap(a, b);
                res = max(res, segQuery(pos_[a] + 1, pos_[b]));
                printf("%d\n", res);
            }
        }
    }
    return 0;
}
