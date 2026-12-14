#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 60005;
const int MAXSEG = 4 * MAXN;

int n, q;
vector<pair<int, ll> > G[MAXN];
int parent_[MAXN], heavy[MAXN], sz[MAXN], top_[MAXN], dfn[MAXN], rev_[MAXN], timer_;
ll edgeUp[MAXN], dis_[MAXN];
int segN;

ll segMx[MAXSEG], segSum[MAXSEG], segSumW[MAXSEG], lazy_[MAXSEG];

void buildSeg(int idx, int l, int r) {
    lazy_[idx] = 0;
    segMx[idx] = 0;
    segSum[idx] = 0;
    if (l == r) {
        int u = rev_[l];
        segSumW[idx] = edgeUp[u];
        return;
    }
    int mid = (l + r) >> 1;
    buildSeg(idx << 1, l, mid);
    buildSeg(idx << 1 | 1, mid + 1, r);
    segSumW[idx] = segSumW[idx << 1] + segSumW[idx << 1 | 1];
}

inline void applyNode(int idx, ll v) {
    segMx[idx] += v;
    segSum[idx] += v * segSumW[idx];
    lazy_[idx] += v;
}
inline void pushDown(int idx) {
    if (lazy_[idx] != 0) {
        applyNode(idx << 1, lazy_[idx]);
        applyNode(idx << 1 | 1, lazy_[idx]);
        lazy_[idx] = 0;
    }
}
void rangeAdd(int idx, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) { applyNode(idx, v); return; }
    pushDown(idx);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(idx << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(idx << 1 | 1, mid + 1, r, ql, qr, v);
    segMx[idx] = max(segMx[idx << 1], segMx[idx << 1 | 1]);
    segSum[idx] = segSum[idx << 1] + segSum[idx << 1 | 1];
}
ll rangeSum(int idx, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segSum[idx];
    pushDown(idx);
    int mid = (l + r) >> 1;
    ll res = 0;
    if (ql <= mid) res += rangeSum(idx << 1, l, mid, ql, qr);
    if (qr > mid) res += rangeSum(idx << 1 | 1, mid + 1, r, ql, qr);
    return res;
}
int findCentroid(int idx, int l, int r, ll totalW) {
    if (l == r) return rev_[l];
    pushDown(idx);
    int mid = (l + r) >> 1;
    if (segMx[idx << 1 | 1] * 2 >= totalW)
        return findCentroid(idx << 1 | 1, mid + 1, r, totalW);
    return findCentroid(idx << 1, l, mid, totalW);
}

void pathAdd(int u, ll v) {
    while (u != 0) {
        int t = top_[u];
        rangeAdd(1, 1, n, dfn[t], dfn[u], v);
        u = parent_[t];
    }
}
ll pathQuery(int u) {
    ll res = 0;
    while (u != 0) {
        int t = top_[u];
        res += rangeSum(1, 1, n, dfn[t], dfn[u]);
        u = parent_[t];
    }
    return res;
}

int main() {
    if (scanf("%d%d", &n, &q) != 2) return 0;
    for (int i = 0; i < n - 1; i++) {
        int u, v; ll w; scanf("%d%d%lld", &u, &v, &w);
        G[u].push_back(make_pair(v, w));
        G[v].push_back(make_pair(u, w));
    }
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    parent_[1] = 0; dis_[1] = 0; edgeUp[1] = 0;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < G[u].size(); i++) {
            int v = G[u][i].first; ll w = G[u][i].second;
            if (v == parent_[u]) continue;
            parent_[v] = u;
            edgeUp[v] = w;
            dis_[v] = dis_[u] + w;
            st.push_back(v);
        }
    }
    for (int i = 1; i <= n; i++) { sz[i] = 1; heavy[i] = 0; }
    for (int i = (int)order.size() - 1; i > 0; i--) {
        int u = order[i];
        int p = parent_[u];
        sz[p] += sz[u];
        if (heavy[p] == 0 || sz[u] > sz[heavy[p]]) heavy[p] = u;
    }
    timer_ = 0;
    vector<int> st2;
    top_[1] = 1;
    st2.push_back(1);
    while (!st2.empty()) {
        int u = st2.back(); st2.pop_back();
        dfn[u] = ++timer_;
        rev_[timer_] = u;
        for (size_t i = 0; i < G[u].size(); i++) {
            int v = G[u][i].first;
            if (v == parent_[u] || v == heavy[u]) continue;
            top_[v] = v;
            st2.push_back(v);
        }
        if (heavy[u]) {
            top_[heavy[u]] = top_[u];
            st2.push_back(heavy[u]);
        }
    }
    buildSeg(1, 1, n);
    ll totalW = 0, S = 0;
    while (q--) {
        int u; ll e; scanf("%d%lld", &u, &e);
        totalW += e;
        S += e * dis_[u];
        pathAdd(u, e);
        int c = findCentroid(1, 1, n, totalW);
        ll Gc = pathQuery(c);
        ll ans = totalW * dis_[c] + S - 2 * Gc;
        printf("%lld\n", ans);
    }
    return 0;
}
