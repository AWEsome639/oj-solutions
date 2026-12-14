#include <bits/stdc++.h>
using namespace std;

struct Node {
    int lmax, rmax, tot, ans;
};

Node combine(const Node& u, const Node& v) {
    Node w;
    w.tot = u.tot + v.tot;
    w.lmax = max(u.lmax, u.tot + v.lmax);
    w.rmax = max(u.rmax + v.tot, v.rmax);
    w.ans = max(max(u.ans + v.tot, u.tot + v.ans), u.lmax + v.rmax);
    return w;
}

int n, q;
string s;
vector<Node> seg;

void build(int p, int l, int r) {
    if (l == r) {
        int v = (s[l] == 'T') ? 1 : -1;
        seg[p].tot = v;
        seg[p].lmax = max(0, v);
        seg[p].rmax = max(0, v);
        seg[p].ans = max(0, v);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    seg[p] = combine(seg[p * 2], seg[p * 2 + 1]);
}

Node query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[p];
    int mid = (l + r) / 2;
    if (qr <= mid) return query(p * 2, l, mid, ql, qr);
    if (ql > mid) return query(p * 2 + 1, mid + 1, r, ql, qr);
    return combine(query(p * 2, l, mid, ql, qr),
                   query(p * 2 + 1, mid + 1, r, ql, qr));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> s >> q;
    seg.resize(4 * n + 5);
    build(1, 0, n - 1);
    while (q--) {
        int l, r;
        cin >> l >> r;
        Node res = query(1, 0, n - 1, l - 1, r - 1);
        cout << res.ans << '\n';
    }
    return 0;
}
// Time: O((N+Q) log N), Memory: O(N)
