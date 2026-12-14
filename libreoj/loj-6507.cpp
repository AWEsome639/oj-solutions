#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
int n, m;
int A[MAXN];

struct Node {
    int mn, mx;
    int tagAnd, tagOr;
} tr[MAXN * 4];

void applyAnd(int p, int x) {
    tr[p].mn &= x;
    tr[p].mx &= x;
    tr[p].tagAnd &= x;
    tr[p].tagOr &= x;
}
void applyOr(int p, int x) {
    tr[p].mn |= x;
    tr[p].mx |= x;
    tr[p].tagOr |= x;
}
void pushDown(int p) {
    if (tr[p].tagAnd != INT_MAX) {
        applyAnd(p << 1, tr[p].tagAnd);
        applyAnd(p << 1 | 1, tr[p].tagAnd);
        tr[p].tagAnd = INT_MAX;
    }
    if (tr[p].tagOr != 0) {
        applyOr(p << 1, tr[p].tagOr);
        applyOr(p << 1 | 1, tr[p].tagOr);
        tr[p].tagOr = 0;
    }
}
void pushUp(int p) {
    tr[p].mn = min(tr[p << 1].mn, tr[p << 1 | 1].mn);
    tr[p].mx = max(tr[p << 1].mx, tr[p << 1 | 1].mx);
}
void build(int p, int l, int r) {
    tr[p].tagAnd = INT_MAX;
    tr[p].tagOr = 0;
    if (l == r) {
        tr[p].mn = tr[p].mx = A[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pushUp(p);
}
void updAnd(int p, int l, int r, int ql, int qr, int x) {
    if (ql <= l && r <= qr) {
        if ((tr[p].mx & ~x) == 0) return;
        applyAnd(p, x);
        return;
    }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) updAnd(p << 1, l, mid, ql, qr, x);
    if (qr > mid) updAnd(p << 1 | 1, mid + 1, r, ql, qr, x);
    pushUp(p);
}
void updOr(int p, int l, int r, int ql, int qr, int x) {
    if (ql <= l && r <= qr) {
        if ((tr[p].mn & x) == x) return;
        applyOr(p, x);
        return;
    }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) updOr(p << 1, l, mid, ql, qr, x);
    if (qr > mid) updOr(p << 1 | 1, mid + 1, r, ql, qr, x);
    pushUp(p);
}
int queryMin(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tr[p].mn;
    pushDown(p);
    int mid = (l + r) >> 1;
    int ans = INT_MAX;
    if (ql <= mid) ans = min(ans, queryMin(p << 1, l, mid, ql, qr));
    if (qr > mid) ans = min(ans, queryMin(p << 1 | 1, mid + 1, r, ql, qr));
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> A[i];
    build(1, 1, n);
    while (m--) {
        int op, l, r, x;
        cin >> op >> l >> r;
        if (op == 1) {
            cin >> x;
            updAnd(1, 1, n, l, r, x);
        } else if (op == 2) {
            cin >> x;
            updOr(1, 1, n, l, r, x);
        } else {
            cout << queryMin(1, 1, n, l, r) << '\n';
        }
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n)
