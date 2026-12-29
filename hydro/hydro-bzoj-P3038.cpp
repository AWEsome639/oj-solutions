#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll isqrtll(ll x) {
    if (x <= 1) return x;
    ll r = (ll)sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) r++;
    while (r * r > x) r--;
    return r;
}
struct SegTree {
    int n;
    vector<ll> sum, mx;
    SegTree(const vector<ll>& a) {
        n = (int)a.size() - 1;
        sum.assign(4 * n + 4, 0);
        mx.assign(4 * n + 4, 0);
        build(1, 1, n, a);
    }
    void build(int node, int l, int r, const vector<ll>& a) {
        if (l == r) { sum[node] = mx[node] = a[l]; return; }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, a);
        build(node << 1 | 1, mid + 1, r, a);
        pull(node);
    }
    void pull(int node) {
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
        mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
    }
    void update(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql || mx[node] <= 1) return;
        if (l == r) {
            sum[node] = mx[node] = isqrtll(sum[node]);
            return;
        }
        int mid = (l + r) >> 1;
        update(node << 1, l, mid, ql, qr);
        update(node << 1 | 1, mid + 1, r, ql, qr);
        pull(node);
    }
    ll query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[node];
        int mid = (l + r) >> 1;
        return query(node << 1, l, mid, ql, qr) + query(node << 1 | 1, mid + 1, r, ql, qr);
    }
    void update(int l, int r) { update(1, 1, n, l, r); }
    ll query(int l, int r) { return query(1, 1, n, l, r); }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    SegTree st(a);
    int m;
    if (!(cin >> m)) return 0;
    for (int i = 0; i < m; i++) {
        int k, l, r;
        cin >> k >> l >> r;
        if (l > r) swap(l, r);
        if (k == 0) st.update(l, r);
        else cout << st.query(l, r) << "\n";
    }
    return 0;
}
