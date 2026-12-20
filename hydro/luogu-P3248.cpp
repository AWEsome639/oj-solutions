#include <bits/stdc++.h>
using namespace std;

struct PersistSeg {
    struct Node { int l, r, sum; };
    vector<Node> tr;
    int n;
    PersistSeg(int n) : n(n) {
        tr.reserve((size_t)n * 20);
        tr.push_back({0, 0, 0});
    }
    int update(int prev, int l, int r, int pos) {
        int cur = (int)tr.size();
        Node tmp = tr[prev];
        tr.push_back(tmp);
        tr[cur].sum++;
        if (l != r) {
            int mid = (l + r) >> 1;
            if (pos <= mid) {
                int child = update(tr[prev].l, l, mid, pos);
                tr[cur].l = child;
            } else {
                int child = update(tr[prev].r, mid + 1, r, pos);
                tr[cur].r = child;
            }
        }
        return cur;
    }
    int kth(int u, int v, int l, int r, int k) const {
        if (l == r) return l;
        int mid = (l + r) >> 1;
        int cnt = tr[tr[v].l].sum - tr[tr[u].l].sum;
        if (k <= cnt) return kth(tr[u].l, tr[v].l, l, mid, k);
        return kth(tr[u].r, tr[v].r, mid + 1, r, k - cnt);
    }
};

int main() {
    int N, M, Q;
    if (scanf("%d %d %d", &N, &M, &Q) != 3) return 0;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(N + 1, 0), depth(N + 1, 0), tin(N + 1, 0), tout(N + 1, 0), euler(N + 1, 0);
    vector<int> itIdx(N + 1, 0);
    vector<int> stk;
    stk.reserve(N);
    int timer = 0;
    stk.push_back(1);
    parent[1] = 0;
    depth[1] = 0;
    tin[1] = ++timer;
    euler[timer] = 1;
    while (!stk.empty()) {
        int u = stk.back();
        if (itIdx[u] < (int)adj[u].size()) {
            int v = adj[u][itIdx[u]++];
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            tin[v] = ++timer;
            euler[timer] = v;
            stk.push_back(v);
        } else {
            tout[u] = timer;
            stk.pop_back();
        }
    }

    const int LOGT = 18;
    vector<vector<int>> upT(LOGT, vector<int>(N + 1, 0));
    for (int v = 1; v <= N; v++) upT[0][v] = parent[v];
    for (int j = 1; j < LOGT; j++) {
        for (int v = 1; v <= N; v++) upT[j][v] = upT[j - 1][upT[j - 1][v]];
    }
    auto lcaTemplate = [&](int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOGT; j++) {
            if (diff & (1 << j)) u = upT[j][u];
        }
        if (u == v) return u;
        for (int j = LOGT - 1; j >= 0; j--) {
            if (upT[j][u] != upT[j][v]) {
                u = upT[j][u];
                v = upT[j][v];
            }
        }
        return upT[0][u];
    };

    PersistSeg pst(N);
    vector<int> roots(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        roots[i] = pst.update(roots[i - 1], 1, N, euler[i]);
    }

    vector<int> a(M + 1, 1);
    vector<long long> start(M + 1, 1);
    vector<long long> blockSize(M + 1, 0);
    blockSize[0] = tout[1] - tin[1] + 1;

    vector<int> fa(M + 1, 0);
    vector<int> origB(M + 1, 0);
    vector<long long> distRoot(M + 1, 0);
    vector<int> level(M + 1, 0);
    const int LOGB = 18;
    vector<vector<int>> upB(LOGB, vector<int>(M + 1, 0));

    auto blockOf = [&](long long x, int last) {
        int lo = 0, hi = last;
        while (lo < hi) {
            int mid = (lo + hi + 1) >> 1;
            if (start[mid] <= x) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    };

    auto mapNode = [&](int blk, long long x) {
        int rank = (int)(x - start[blk] + 1);
        int node = a[blk];
        return pst.kth(roots[tin[node] - 1], roots[tout[node]], 1, N, rank);
    };

    for (int i = 1; i <= M; i++) {
        int x;
        long long to;
        scanf("%d %lld", &x, &to);
        a[i] = x;
        blockSize[i] = tout[x] - tin[x] + 1;
        start[i] = start[i - 1] + blockSize[i - 1];

        int pb = blockOf(to, i - 1);
        int origTo = mapNode(pb, to);
        fa[i] = pb;
        origB[i] = origTo;
        distRoot[i] = distRoot[pb] + 1 + (long long)depth[origTo] - (long long)depth[a[pb]];
        level[i] = level[pb] + 1;
    }

    for (int i = 0; i <= M; i++) upB[0][i] = (i == 0 ? 0 : fa[i]);
    for (int j = 1; j < LOGB; j++) {
        for (int i = 0; i <= M; i++) upB[j][i] = upB[j - 1][upB[j - 1][i]];
    }
    auto liftBlock = [&](int u, int k) {
        for (int j = 0; j < LOGB; j++) {
            if (k & (1 << j)) u = upB[j][u];
        }
        return u;
    };
    auto lcaBlock = [&](int u, int v) {
        if (level[u] < level[v]) swap(u, v);
        int diff = level[u] - level[v];
        for (int j = 0; j < LOGB; j++) {
            if (diff & (1 << j)) u = upB[j][u];
        }
        if (u == v) return u;
        for (int j = LOGB - 1; j >= 0; j--) {
            if (upB[j][u] != upB[j][v]) {
                u = upB[j][u];
                v = upB[j][v];
            }
        }
        return upB[0][u];
    };

    while (Q--) {
        long long f, t;
        scanf("%lld %lld", &f, &t);
        int bf = blockOf(f, M), bt = blockOf(t, M);
        int of = mapNode(bf, f), ot = mapNode(bt, t);
        long long ans;
        if (bf == bt) {
            int l = lcaTemplate(of, ot);
            ans = (long long)depth[of] + depth[ot] - 2LL * depth[l];
        } else {
            int l = lcaBlock(bf, bt);
            int e1, e2;
            long long c1 = 0, c2 = 0;
            if (bf == l) {
                e1 = of;
            } else {
                int c = liftBlock(bf, level[bf] - level[l] - 1);
                e1 = origB[c];
                c1 = ((long long)depth[of] - (long long)depth[a[bf]])
                   + (distRoot[bf] - distRoot[c] + 1);
            }
            if (bt == l) {
                e2 = ot;
            } else {
                int c = liftBlock(bt, level[bt] - level[l] - 1);
                e2 = origB[c];
                c2 = ((long long)depth[ot] - (long long)depth[a[bt]])
                   + (distRoot[bt] - distRoot[c] + 1);
            }
            int mid = lcaTemplate(e1, e2);
            long long din = (long long)depth[e1] + depth[e2] - 2LL * depth[mid];
            ans = c1 + din + c2;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
