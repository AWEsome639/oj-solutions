#include <bits/stdc++.h>
using namespace std;
static const int MAXV = 200000;
static const int MAXNODE = 4600000;
int lc[MAXNODE], rc[MAXNODE], sumNode[MAXNODE];
int nodeCnt = 0;
int update(int prev, int l, int r, int pos) {
    int u = ++nodeCnt;
    lc[u] = lc[prev];
    rc[u] = rc[prev];
    sumNode[u] = sumNode[prev] + 1;
    if (l == r) return u;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[u] = update(lc[prev], l, mid, pos);
    else rc[u] = update(rc[prev], mid + 1, r, pos);
    return u;
}
int countLE(int rroot, int lroot, int x, int l, int r) {
    if (x < l) return 0;
    if (r <= x) return sumNode[rroot] - sumNode[lroot];
    int mid = (l + r) >> 1;
    int res = countLE(lc[rroot], lc[lroot], x, l, mid);
    if (x > mid) res += countLE(rc[rroot], rc[lroot], x, mid + 1, r);
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<int> root(n + 1, 0);
    for (int i = 1; i <= n; i++) root[i] = update(root[i - 1], 0, MAXV, a[i]);
    while (m--) {
        int b, x, l, r;
        cin >> b >> x >> l >> r;
        int ypref = 0;
        for (int k = 17; k >= 0; k--) {
            int bbit = (b >> k) & 1;
            int want = bbit ^ 1;
            int cand = ypref | (want << k);
            int lo = cand - x;
            int hi = cand + (1 << k) - 1 - x;
            if (lo < 0) lo = 0;
            if (hi > MAXV) hi = MAXV;
            int cnt = 0;
            if (lo <= hi) {
                cnt = countLE(root[r], root[l - 1], hi, 0, MAXV);
                if (lo > 0) cnt -= countLE(root[r], root[l - 1], lo - 1, 0, MAXV);
            }
            if (cnt > 0) ypref = cand;
            else ypref |= (bbit << k);
        }
        cout << (b ^ ypref) << "\n";
    }
    return 0;
}
