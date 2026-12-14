#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000 + 5;

int tree[MAXN * 4];
bool lazyTag[MAXN * 4];

void pushDown(int p, int l, int r) {
    if (!lazyTag[p] || l == r) {
        lazyTag[p] = false;
        return;
    }

    int mid = (l + r) >> 1;
    int left = p << 1;
    int right = left | 1;

    tree[left] = (mid - l + 1) - tree[left];
    lazyTag[left] = !lazyTag[left];

    tree[right] = (r - mid) - tree[right];
    lazyTag[right] = !lazyTag[right];

    lazyTag[p] = false;
}

void update(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        tree[p] = (r - l + 1) - tree[p];
        lazyTag[p] = !lazyTag[p];
        return;
    }

    pushDown(p, l, r);

    int mid = (l + r) >> 1;
    if (ql <= mid) {
        update(p << 1, l, mid, ql, qr);
    }
    if (qr > mid) {
        update(p << 1 | 1, mid + 1, r, ql, qr);
    }

    tree[p] = tree[p << 1] + tree[p << 1 | 1];
}

int query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return tree[p];
    }

    pushDown(p, l, r);

    int mid = (l + r) >> 1;
    int result = 0;

    if (ql <= mid) {
        result += query(p << 1, l, mid, ql, qr);
    }
    if (qr > mid) {
        result += query(p << 1 | 1, mid + 1, r, ql, qr);
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    while (m--) {
        int c, a, b;
        cin >> c >> a >> b;

        if (a > b) {
            swap(a, b);
        }

        if (c == 0) {
            update(1, 1, n, a, b);
        } else {
            cout << query(1, 1, n, a, b) << '\n';
        }
    }

    return 0;
}
