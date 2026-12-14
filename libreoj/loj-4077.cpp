#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<vector<pair<int,int>>> g;
vector<int> par, dep, heavy, sz, top, pos, edgeLen;
vector<long long> depLen;
int curPos;

vector<long long> segLen, segLenSz, lazy;

void apply(int p, long long inc) {
    segLenSz[p] += inc * segLen[p];
    lazy[p] += inc;
}
void pushDown(int p) {
    if (lazy[p]) {
        apply(p << 1, lazy[p]);
        apply(p << 1 | 1, lazy[p]);
        lazy[p] = 0;
    }
}
void build(int p, int l, int r, vector<int>& lenAt) {
    lazy[p] = 0;
    if (l == r) {
        segLen[p] = lenAt[l];
        segLenSz[p] = 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid, lenAt);
    build(p << 1 | 1, mid + 1, r, lenAt);
    segLen[p] = segLen[p << 1] + segLen[p << 1 | 1];
    segLenSz[p] = segLenSz[p << 1] + segLenSz[p << 1 | 1];
}
void addRange(int p, int l, int r, int ql, int qr, long long inc) {
    if (ql <= l && r <= qr) { apply(p, inc); return; }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) addRange(p << 1, l, mid, ql, qr, inc);
    if (qr > mid) addRange(p << 1 | 1, mid + 1, r, ql, qr, inc);
    segLenSz[p] = segLenSz[p << 1] + segLenSz[p << 1 | 1];
}
long long queryRange(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segLenSz[p];
    pushDown(p);
    int mid = (l + r) >> 1;
    if (qr <= mid) return queryRange(p << 1, l, mid, ql, qr);
    if (ql > mid) return queryRange(p << 1 | 1, mid + 1, r, ql, qr);
    return queryRange(p << 1, l, mid, ql, qr) + queryRange(p << 1 | 1, mid + 1, r, ql, qr);
}

void pathAdd(int u) {
    while (top[u] != 1) {
        addRange(1, 1, n, pos[top[u]], pos[u], 1);
        u = par[top[u]];
    }
    addRange(1, 1, n, pos[1], pos[u], 1);
}
long long pathQuery(int u) {
    long long s = 0;
    while (top[u] != 1) {
        s += queryRange(1, 1, n, pos[top[u]], pos[u]);
        u = par[top[u]];
    }
    s += queryRange(1, 1, n, pos[1], pos[u]);
    return s;
}

int main() {
    scanf("%d %d", &n, &k);
    g.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        g[a].push_back({b, c});
        g[b].push_back({a, c});
    }
    par.assign(n + 1, 0);
    dep.assign(n + 1, 0);
    depLen.assign(n + 1, 0);
    edgeLen.assign(n + 1, 0);
    vector<int> order; order.reserve(n);
    vector<bool> vis(n + 1, false);
    queue<int> bq;
    bq.push(1); vis[1] = true;
    while (!bq.empty()) {
        int u = bq.front(); bq.pop();
        order.push_back(u);
        for (auto e : g[u]) {
            int v = e.first;
            if (!vis[v]) {
                vis[v] = true;
                par[v] = u;
                dep[v] = dep[u] + 1;
                depLen[v] = depLen[u] + e.second;
                edgeLen[v] = e.second;
                bq.push(v);
            }
        }
    }
    sz.assign(n + 1, 1);
    heavy.assign(n + 1, 0);
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i];
        if (par[u]) {
            sz[par[u]] += sz[u];
            if (heavy[par[u]] == 0 || sz[u] > sz[heavy[par[u]]]) heavy[par[u]] = u;
        }
    }
    top.assign(n + 1, 0);
    pos.assign(n + 1, 0);
    curPos = 0;
    vector<int> lenAt(n + 1);
    stack<pair<int,int>> st;
    st.push({1, 1});
    while (!st.empty()) {
        int u = st.top().first, t = st.top().second; st.pop();
        int cur = u;
        while (cur) {
            top[cur] = t;
            pos[cur] = ++curPos;
            lenAt[curPos] = edgeLen[cur];
            for (auto e : g[cur]) {
                int v = e.first;
                if (v != par[cur] && v != heavy[cur]) st.push({v, v});
            }
            cur = heavy[cur];
        }
    }
    segLen.assign(4 * n + 5, 0);
    segLenSz.assign(4 * n + 5, 0);
    lazy.assign(4 * n + 5, 0);
    build(1, 1, n, lenAt);

    long long D = 0;
    long long Sdepth = 0;
    int K = 1;
    pathAdd(1);
    for (int i = 0; i < k; i++) {
        int u;
        scanf("%d", &u);
        long long lcaSum = pathQuery(u);
        long long delta = depLen[u] * K + Sdepth - 2 * lcaSum;
        D += delta;
        Sdepth += depLen[u];
        pathAdd(u);
        K++;
        printf("%lld\n", 2 * D);
    }
    return 0;
}
// Time: O((n+k) log^2 n), Memory: O(n)
