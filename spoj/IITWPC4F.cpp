#include <bits/stdc++.h>
using namespace std;

// ASCII comment: Segment Tree with Lazy Propagation for range flip and range sum

const int MAXN = 100005; // 0..100000

struct SegmentTree {
    int n;
    vector<int> tree, lazy;

    SegmentTree(int n_) : n(n_), tree(4 * n_, 0), lazy(4 * n_, 0) {}

    // Flip range [l, r]
    void update(int l, int r) { update(1, 0, n - 1, l, r); }

    void update(int node, int nl, int nr, int l, int r) {
        if (lazy[node]) {
            tree[node] = (nr - nl + 1) - tree[node];
            if (nl != nr) {
                lazy[node * 2] ^= 1;
                lazy[node * 2 + 1] ^= 1;
            }
            lazy[node] = 0;
        }
        if (nr < l || nl > r) return;
        if (l <= nl && nr <= r) {
            tree[node] = (nr - nl + 1) - tree[node];
            if (nl != nr) {
                lazy[node * 2] ^= 1;
                lazy[node * 2 + 1] ^= 1;
            }
            return;
        }
        int mid = (nl + nr) / 2;
        update(node * 2, nl, mid, l, r);
        update(node * 2 + 1, mid + 1, nr, l, r);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    // Query sum in [l, r]
    int query(int l, int r) { return query(1, 0, n - 1, l, r); }

    int query(int node, int nl, int nr, int l, int r) {
        if (nr < l || nl > r) return 0;
        if (lazy[node]) {
            tree[node] = (nr - nl + 1) - tree[node];
            if (nl != nr) {
                lazy[node * 2] ^= 1;
                lazy[node * 2 + 1] ^= 1;
            }
            lazy[node] = 0;
        }
        if (l <= nl && nr <= r) return tree[node];
        int mid = (nl + nr) / 2;
        return query(node * 2, nl, mid, l, r) + query(node * 2 + 1, mid + 1, nr, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    SegmentTree segX(MAXN), segY(MAXN);

    for (int q = 0; q < Q; ++q) {
        string type;
        cin >> type;
        if (type == "x") {
            int l, r;
            cin >> l >> r;
            segX.update(l, r);
        } else if (type == "y") {
            int l, r;
            cin >> l >> r;
            segY.update(l, r);
        } else if (type == "q") {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            // Ensure x1 <= x2, y1 <= y2
            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);

            int cntX = segX.query(x1, x2);
            int cntY = segY.query(y1, y2);
            int totalX = x2 - x1 + 1;
            int totalY = y2 - y1 + 1;

            // Number of lamps ON = cntX * (totalY - cntY) + (totalX - cntX) * cntY
            // (i.e., (x odd, y even) + (x even, y odd))
            long long ans = 1LL * cntX * (totalY - cntY) + 1LL * (totalX - cntX) * cntY;
            cout << ans << '\n';
        }
    }
    return 0;
}
