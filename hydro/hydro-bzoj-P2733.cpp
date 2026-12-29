#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 100000 + 5;
static const int MAXNODE = 2600000 + 5;
int lc[MAXNODE], rc[MAXNODE], cnt[MAXNODE];
int nodeCnt = 0;
int newNode() {
    ++nodeCnt;
    lc[nodeCnt] = rc[nodeCnt] = cnt[nodeCnt] = 0;
    return nodeCnt;
}
int insertNode(int l, int r, int pos) {
    int u = newNode();
    cnt[u] = 1;
    if (l == r) return u;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[u] = insertNode(l, mid, pos);
    else rc[u] = insertNode(mid + 1, r, pos);
    return u;
}
int mergeTree(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    lc[a] = mergeTree(lc[a], lc[b]);
    rc[a] = mergeTree(rc[a], rc[b]);
    cnt[a] += cnt[b];
    return a;
}
int kth(int u, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int leftCnt = lc[u] ? cnt[lc[u]] : 0;
    if (k <= leftCnt) return kth(lc[u], l, mid, k);
    return kth(rc[u], mid + 1, r, k - leftCnt);
}
int dsu[MAXN], root[MAXN];
int findSet(int x) {
    while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; }
    return x;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> rankOf(n + 1), idAtRank(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> rankOf[i];
        idAtRank[rankOf[i]] = i;
    }
    for (int i = 1; i <= n; i++) {
        dsu[i] = i;
        root[i] = insertNode(1, n, rankOf[i]);
    }
    auto unite = [&](int x, int y) {
        int fx = findSet(x), fy = findSet(y);
        if (fx == fy) return;
        dsu[fy] = fx;
        root[fx] = mergeTree(root[fx], root[fy]);
    };
    for (int i = 0; i < m; i++) {
        int x, y; cin >> x >> y;
        unite(x, y);
    }
    int q;
    cin >> q;
    while (q--) {
        char op; int x, y;
        cin >> op >> x >> y;
        if (op == 'B') {
            unite(x, y);
        } else {
            int fx = findSet(x);
            int total = cnt[root[fx]];
            if (y > total) { cout << -1 << "\n"; }
            else {
                int rk = kth(root[fx], 1, n, y);
                cout << idAtRank[rk] << "\n";
            }
        }
    }
    return 0;
}
