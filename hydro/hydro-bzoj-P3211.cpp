#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 100005;
long long sumv[4 * MAXN];
long long mxv[4 * MAXN];
void build(int node, int l, int r, const vector<long long>& a) {
    if (l == r) { sumv[node] = mxv[node] = a[l]; return; }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid, a);
    build(node << 1 | 1, mid + 1, r, a);
    sumv[node] = sumv[node << 1] + sumv[node << 1 | 1];
    mxv[node] = max(mxv[node << 1], mxv[node << 1 | 1]);
}
void update(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql || mxv[node] <= 1) return;
    if (l == r) {
        long long v = (long long)sqrt((long double)mxv[node]);
        while ((v + 1) * (v + 1) <= mxv[node]) v++;
        while (v * v > mxv[node]) v--;
        sumv[node] = mxv[node] = v;
        return;
    }
    int mid = (l + r) >> 1;
    update(node << 1, l, mid, ql, qr);
    update(node << 1 | 1, mid + 1, r, ql, qr);
    sumv[node] = sumv[node << 1] + sumv[node << 1 | 1];
    mxv[node] = max(mxv[node << 1], mxv[node << 1 | 1]);
}
long long query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return sumv[node];
    int mid = (l + r) >> 1;
    return query(node << 1, l, mid, ql, qr) + query(node << 1 | 1, mid + 1, r, ql, qr);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n, a);
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int x, l, r;
        cin >> x >> l >> r;
        if (x == 1) cout << query(1, 1, n, l, r) << "\n";
        else update(1, 1, n, l, r);
    }
    return 0;
}
