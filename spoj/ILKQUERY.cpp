#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int MAXNODES = 2400000;
static int cnt[MAXNODES], lch[MAXNODES], rch[MAXNODES];
static int rootv[MAXN];
static int nodes = 0;

static int build(int l, int r) {
    int t = ++nodes;
    cnt[t] = 0; lch[t] = rch[t] = 0;
    if (l == r) return t;
    int mid = (l + r) >> 1;
    lch[t] = build(l, mid);
    rch[t] = build(mid + 1, r);
    return t;
}

static int update(int prev, int l, int r, int pos) {
    int t = ++nodes;
    cnt[t] = cnt[prev] + 1; lch[t] = lch[prev]; rch[t] = rch[prev];
    if (l == r) return t;
    int mid = (l + r) >> 1;
    if (pos <= mid) lch[t] = update(lch[prev], l, mid, pos);
    else rch[t] = update(rch[prev], mid + 1, r, pos);
    return t;
}

static int kth(int t, int l, int r, int k) {
    while (l < r) {
        int mid = (l + r) >> 1;
        int leftCount = cnt[lch[t]];
        if (k <= leftCount) { t = lch[t]; r = mid; }
        else { k -= leftCount; t = rch[t]; l = mid + 1; }
    }
    return l;
}

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    vector<long long> a(n);
    vector<long long> comp;
    comp.reserve(n);
    for (int i = 0; i < n; i++) { scanf("%lld", &a[i]); comp.push_back(a[i]); }
    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());
    int m = (int)comp.size();

    vector<vector<int> > pos(m);
    vector<int> idx(n);
    for (int i = 0; i < n; i++) {
        int p = (int)(lower_bound(comp.begin(), comp.end(), a[i]) - comp.begin());
        idx[i] = p;
        pos[p].push_back(i);
    }

    rootv[0] = build(0, m - 1);
    for (int i = 0; i < n; i++) rootv[i + 1] = update(rootv[i], 0, m - 1, idx[i]);

    string out;
    out.reserve((size_t)q * 8);
    for (int qi = 0; qi < q; qi++) {
        int k, i, l;
        scanf("%d %d %d", &k, &i, &l);
        int p = kth(rootv[i + 1], 0, m - 1, k);
        int ans = -1;
        if ((int)pos[p].size() >= l) ans = pos[p][l - 1];
        char buf[16];
        int len = snprintf(buf, sizeof(buf), "%d", ans);
        out.append(buf, len);
        out.push_back('\n');
    }
    fputs(out.c_str(), stdout);
    return 0;
}
