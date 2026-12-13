#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int N = 800000;

int mxA[800005], mxB[800005], tag[800005];

void clear(void) {
    fill(mxA + 1, mxA + N + 1, -INF);
    fill(mxB + 1, mxB + N + 1, -INF);
    fill(tag + 1, tag + N + 1, -INF);
}

inline void pushup(int o) {
    mxA[o] = max(mxA[o << 1], mxA[o << 1 | 1]);
    mxB[o] = max(mxB[o << 1], mxB[o << 1 | 1]);
}

inline void maketag(int o, int k) {
    tag[o] = max(tag[o], k);
    mxB[o] = max(mxB[o], mxA[o] + k);
}

inline void pushdown(int o) {
    maketag(o << 1, tag[o]);
    maketag(o << 1 | 1, tag[o]);
    tag[o] = -INF;
}

void updateA(int o, int l, int r, int x, int k) {
    if (l == r) { mxA[o] = k; return; }
    pushdown(o);
    int mid = l + r >> 1;
    if (x <= mid) updateA(o << 1, l, mid, x, k);
    else updateA(o << 1 | 1, mid + 1, r, x, k);
    pushup(o);
}

void updateB(int o, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) { maketag(o, v); return; }
    pushdown(o);
    int mid = l + r >> 1;
    if (x <= mid) updateB(o << 1, l, mid, x, y, v);
    if (mid < y) updateB(o << 1 | 1, mid + 1, r, x, y, v);
    pushup(o);
}

int query(int o, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mxB[o];
    pushdown(o);
    int mid = l + r >> 1, res = -INF;
    if (x <= mid) res = max(res, query(o << 1, l, mid, x, y));
    if (mid < y) res = max(res, query(o << 1 | 1, mid + 1, r, x, y));
    return res;
}

int n, q;
int h[200005], a[200005], b[200005];
int l[200005], r[200005], ans[200005];
vector<pair<int, int> > Q[200005], Ev[200005];

void solve(void) {
    for (int i = 1; i <= n; ++i) { Q[i].clear(); Ev[i].clear(); }
    for (int i = 1; i <= q; ++i) Q[r[i]].emplace_back(l[i], i);
    for (int i = 1; i <= n; ++i) {
        if (i + a[i] <= n) Ev[i + a[i]].emplace_back(i, h[i]);
        if (i + b[i] + 1 <= n) Ev[i + b[i] + 1].emplace_back(i, -INF);
    }
    for (int i = 1; i <= n; ++i) {
        for (size_t t = 0; t < Ev[i].size(); ++t)
            updateA(1, 1, n, Ev[i][t].first, Ev[i][t].second);
        if (i - a[i] >= 1)
            updateB(1, 1, n, max(1, i - b[i]), i - a[i], -h[i]);
        for (size_t t = 0; t < Q[i].size(); ++t)
            ans[Q[i][t].second] = max(ans[Q[i][t].second],
                                      query(1, 1, n, Q[i][t].first, i));
    }
}

int main(void) {
    ios::sync_with_stdio(0);
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> h[i] >> a[i] >> b[i];
    cin >> q;
    memset(ans, -1, sizeof ans);
    for (int i = 1; i <= q; ++i) cin >> l[i] >> r[i];
    clear(); solve();
    reverse(h + 1, h + n + 1);
    reverse(a + 1, a + n + 1);
    reverse(b + 1, b + n + 1);
    for (int i = 1; i <= q; ++i) {
        l[i] = n - l[i] + 1;
        r[i] = n - r[i] + 1;
        swap(l[i], r[i]);
    }
    clear(); solve();
    for (int i = 1; i <= q; ++i) cout << ans[i] << "\n";
    return 0;
}
// Time: O((n + q) log n), Memory: O(n + q)
