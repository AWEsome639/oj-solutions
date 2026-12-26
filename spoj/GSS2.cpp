#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const int MAXN = 100005;
static ll mx[4 * MAXN], hmx[4 * MAXN], addt[4 * MAXN], addMax[4 * MAXN];

static void applyAdd(int p, ll v) {
    hmx[p] = max(hmx[p], mx[p] + v);
    mx[p] += v;
    addMax[p] = max(addMax[p], addt[p] + v);
    addt[p] += v;
}
static void pushDown(int p) {
    if (addt[p] == 0 && addMax[p] == 0) return;
    for (int c = p << 1; c <= (p << 1 | 1); c++) {
        hmx[c] = max(hmx[c], mx[c] + addMax[p]);
        mx[c] += addt[p];
        addMax[c] = max(addMax[c], addt[c] + addMax[p]);
        addt[c] += addt[p];
    }
    addt[p] = 0;
    addMax[p] = 0;
}
static void rangeAdd(int p, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) { applyAdd(p, v); return; }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(p << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(p << 1 | 1, mid + 1, r, ql, qr, v);
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    hmx[p] = max(hmx[p << 1], hmx[p << 1 | 1]);
}
static ll queryHist(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return hmx[p];
    pushDown(p);
    int mid = (l + r) >> 1;
    ll res = LLONG_MIN;
    if (ql <= mid) res = max(res, queryHist(p << 1, l, mid, ql, qr));
    if (qr > mid) res = max(res, queryHist(p << 1 | 1, mid + 1, r, ql, qr));
    return res;
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> a(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d", &a[i]);
    int Q;
    scanf("%d", &Q);
    vector<vector<pair<int, int> > > qAt(N + 1);
    for (int i = 0; i < Q; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        qAt[y].push_back(make_pair(x, i));
    }
    vector<ll> ans(Q, 0);
    vector<int> lastVal(200001, 0);
    for (int r = 1; r <= N; r++) {
        int v = a[r];
        int prev = lastVal[v + 100000];
        rangeAdd(1, 1, N, prev + 1, r, v);
        lastVal[v + 100000] = r;
        for (size_t k = 0; k < qAt[r].size(); k++) {
            int x = qAt[r][k].first;
            int id = qAt[r][k].second;
            ll val = queryHist(1, 1, N, x, r);
            if (val < 0) val = 0;
            ans[id] = val;
        }
    }
    string out;
    out.reserve((size_t)Q * 8);
    for (int i = 0; i < Q; i++) {
        out += to_string(ans[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
