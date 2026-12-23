#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum;
    long long pref;
    long long suff;
    long long best;
};

vector<long long> a;
vector<Node> tree;

Node mergeNode(const Node &left, const Node &right) {
    Node res;
    res.sum = left.sum + right.sum;
    res.pref = max(left.pref, left.sum + right.pref);
    res.suff = max(right.suff, right.sum + left.suff);
    res.best = max(max(left.best, right.best), left.suff + right.pref);
    return res;
}

void build(int node, int l, int r) {
    if (l == r) {
        long long v = a[l];
        tree[node] = {v, v, v, v};
        return;
    }

    int mid = l + (r - l) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
    tree[node] = mergeNode(tree[node * 2], tree[node * 2 + 1]);
}

Node query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return tree[node];
    }

    int mid = l + (r - l) / 2;

    if (qr <= mid) {
        return query(node * 2, l, mid, ql, qr);
    }
    if (ql > mid) {
        return query(node * 2 + 1, mid + 1, r, ql, qr);
    }

    Node leftPart = query(node * 2, l, mid, ql, qr);
    Node rightPart = query(node * 2 + 1, mid + 1, r, ql, qr);
    return mergeNode(leftPart, rightPart);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    a.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    tree.assign(4 * n + 5, Node());

    build(1, 1, n);

    int m;
    cin >> m;

    while (m--) {
        int x, y;
        cin >> x >> y;
        Node ans = query(1, 1, n, x, y);
        cout << ans.best << '\n';
    }

    return 0;
}
