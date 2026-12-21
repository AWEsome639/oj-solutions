#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int n, m, q;
int a[MAXN];
int op[MAXN], L[MAXN], R[MAXN];

struct Node {
    int sum;
    int lazy; // -1 none, 0 set 0, 1 set 1
} tree[MAXN * 4];

void build(int node, int l, int r, int val) {
    tree[node].lazy = -1;
    if (l == r) {
        tree[node].sum = (a[l] >= val) ? 1 : 0;
        return;
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid, val);
    build(node * 2 + 1, mid + 1, r, val);
    tree[node].sum = tree[node * 2].sum + tree[node * 2 + 1].sum;
}

void push_down(int node, int l, int r) {
    if (tree[node].lazy != -1) {
        int mid = (l + r) / 2;
        int left_len = mid - l + 1;
        int right_len = r - mid;
        tree[node * 2].lazy = tree[node].lazy;
        tree[node * 2 + 1].lazy = tree[node].lazy;
        if (tree[node].lazy == 0) {
            tree[node * 2].sum = 0;
            tree[node * 2 + 1].sum = 0;
        } else {
            tree[node * 2].sum = left_len;
            tree[node * 2 + 1].sum = right_len;
        }
        tree[node].lazy = -1;
    }
}

int query_sum(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tree[node].sum;
    push_down(node, l, r);
    int mid = (l + r) / 2;
    int res = 0;
    if (ql <= mid) res += query_sum(node * 2, l, mid, ql, qr);
    if (qr > mid) res += query_sum(node * 2 + 1, mid + 1, r, ql, qr);
    return res;
}

void update(int node, int l, int r, int ul, int ur, int val) {
    if (ul <= l && r <= ur) {
        tree[node].lazy = val;
        if (val == 0) tree[node].sum = 0;
        else tree[node].sum = r - l + 1;
        return;
    }
    push_down(node, l, r);
    int mid = (l + r) / 2;
    if (ul <= mid) update(node * 2, l, mid, ul, ur, val);
    if (ur > mid) update(node * 2 + 1, mid + 1, r, ul, ur, val);
    tree[node].sum = tree[node * 2].sum + tree[node * 2 + 1].sum;
}

bool check(int x) {
    build(1, 1, n, x);
    for (int i = 0; i < m; i++) {
        int l = L[i], r = R[i];
        int cnt1 = query_sum(1, 1, n, l, r);
        int len = r - l + 1;
        int cnt0 = len - cnt1;
        if (op[i] == 0) { // ascending: 0s then 1s
            if (cnt0 > 0) update(1, 1, n, l, l + cnt0 - 1, 0);
            if (cnt1 > 0) update(1, 1, n, l + cnt0, r, 1);
        } else { // descending: 1s then 0s
            if (cnt1 > 0) update(1, 1, n, l, l + cnt1 - 1, 1);
            if (cnt0 > 0) update(1, 1, n, l + cnt1, r, 0);
        }
    }
    return query_sum(1, 1, n, q, q) == 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) {
        cin >> op[i] >> L[i] >> R[i];
    }
    cin >> q;
    int lo = 1, hi = n, ans = 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (check(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    cout << ans << "\n";
    return 0;
}
