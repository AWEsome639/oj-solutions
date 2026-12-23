#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    ll sum;
    ll pref;
    ll suff;
    ll best;
};

const int MAXN = 50005;
int n;
ll a[MAXN];
Node tree[4 * MAXN];

Node mergeNode(const Node &left, const Node &right) {
    Node res;
    res.sum = left.sum + right.sum;
    res.pref = max(left.pref, left.sum + right.pref);
    res.suff = max(right.suff, right.sum + left.suff);
    res.best = max(max(left.best, right.best), left.suff + right.pref);
    return res;
}

void build(int p, int l, int r) {
    if (l == r) {
        tree[p].sum = a[l];
        tree[p].pref = a[l];
        tree[p].suff = a[l];
        tree[p].best = a[l];
        return;
    }

    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    tree[p] = mergeNode(tree[p * 2], tree[p * 2 + 1]);
}

void update(int p, int l, int r, int pos, ll val) {
    if (l == r) {
        tree[p].sum = val;
        tree[p].pref = val;
        tree[p].suff = val;
        tree[p].best = val;
        return;
    }

    int mid = (l + r) / 2;
    if (pos <= mid) {
        update(p * 2, l, mid, pos, val);
    } else {
        update(p * 2 + 1, mid + 1, r, pos, val);
    }
    tree[p] = mergeNode(tree[p * 2], tree[p * 2 + 1]);
}

Node query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return tree[p];
    }

    int mid = (l + r) / 2;
    if (qr <= mid) {
        return query(p * 2, l, mid, ql, qr);
    }
    if (ql > mid) {
        return query(p * 2 + 1, mid + 1, r, ql, qr);
    }

    Node leftPart = query(p * 2, l, mid, ql, qr);
    Node rightPart = query(p * 2 + 1, mid + 1, r, ql, qr);
    return mergeNode(leftPart, rightPart);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    build(1, 1, n);

    int m;
    cin >> m;

    while (m--) {
        int op, x;
        ll y;
        cin >> op >> x >> y;

        if (op == 0) {
            update(1, 1, n, x, y);
        } else {
            int l = x;
            int r = (int)y;
            Node ans = query(1, 1, n, l, r);
            cout << ans.best << '\n';
        }
    }

    return 0;
}
