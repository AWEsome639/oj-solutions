#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum, mul, add;
};

int N, M;
long long P;
vector<long long> a;
vector<Node> tree;

void build(int node, int l, int r) {
    tree[node].mul = 1;
    tree[node].add = 0;
    if (l == r) {
        tree[node].sum = a[l] % P;
        return;
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
    tree[node].sum = (tree[node * 2].sum + tree[node * 2 + 1].sum) % P;
}

void apply(int node, int l, int r, long long mul, long long add) {
    tree[node].sum = (tree[node].sum * mul + (r - l + 1) * add) % P;
    tree[node].mul = (tree[node].mul * mul) % P;
    tree[node].add = (tree[node].add * mul + add) % P;
}

void push(int node, int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    apply(node * 2, l, mid, tree[node].mul, tree[node].add);
    apply(node * 2 + 1, mid + 1, r, tree[node].mul, tree[node].add);
    tree[node].mul = 1;
    tree[node].add = 0;
}

void update(int node, int l, int r, int ql, int qr, long long mul, long long add) {
    if (ql <= l && r <= qr) {
        apply(node, l, r, mul, add);
        return;
    }
    push(node, l, r);
    int mid = (l + r) / 2;
    if (ql <= mid) update(node * 2, l, mid, ql, qr, mul, add);
    if (qr > mid) update(node * 2 + 1, mid + 1, r, ql, qr, mul, add);
    tree[node].sum = (tree[node * 2].sum + tree[node * 2 + 1].sum) % P;
}

long long query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return tree[node].sum;
    }
    push(node, l, r);
    int mid = (l + r) / 2;
    long long res = 0;
    if (ql <= mid) res = (res + query(node * 2, l, mid, ql, qr)) % P;
    if (qr > mid) res = (res + query(node * 2 + 1, mid + 1, r, ql, qr)) % P;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> P;
    a.resize(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> a[i];
    }
    tree.resize(4 * N + 5);
    build(1, 1, N);

    cin >> M;
    while (M--) {
        int op, t, g;
        long long c;
        cin >> op >> t >> g;
        if (op == 1) {
            cin >> c;
            update(1, 1, N, t, g, c % P, 0);
        } else if (op == 2) {
            cin >> c;
            update(1, 1, N, t, g, 1, c % P);
        } else {
            cout << query(1, 1, N, t, g) % P << "\n";
        }
    }

    return 0;
}
