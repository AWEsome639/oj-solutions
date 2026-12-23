#include <bits/stdc++.h>
using namespace std;

struct Node {
    int l, r;
    int sum; // -1 means fully ripe lazy
};
vector<Node> seg;

int newNode() {
    seg.push_back({0, 0, 0});
    return (int)seg.size() - 1;
}

int update(int idx, int L, int R, int ql, int qr) {
    if (qr < L || R < ql) return seg[idx].sum;
    if (seg[idx].sum == -1) return -1;
    if (ql <= L && R <= qr) {
        seg[idx].l = seg[idx].r = 0;
        seg[idx].sum = -1;
        return -1;
    }
    int mid = L + (R - L) / 2;
    if (ql <= mid) {
        int lc = seg[idx].l;
        if (!lc) {
            lc = newNode();
            seg[idx].l = lc;
        }
        update(lc, L, mid, ql, qr);
    }
    if (qr > mid) {
        int rc = seg[idx].r;
        if (!rc) {
            rc = newNode();
            seg[idx].r = rc;
        }
        update(rc, mid + 1, R, ql, qr);
    }
    int lc = seg[idx].l, rc = seg[idx].r;
    long long s = 0;
    if (lc) s += (seg[lc].sum == -1 ? (mid - L + 1) : seg[lc].sum);
    if (rc) s += (seg[rc].sum == -1 ? (R - mid) : seg[rc].sum);
    seg[idx].sum = (int)s;
    return seg[idx].sum;
}

int query(int idx, int L, int R, int ql, int qr) {
    if (!idx || qr < L || R < ql) return 0;
    if (ql <= L && R <= qr) return seg[idx].sum == -1 ? (R - L + 1) : seg[idx].sum;
    if (seg[idx].sum == -1) {
        int a = max(L, ql), b = min(R, qr);
        return b >= a ? b - a + 1 : 0;
    }
    int mid = L + (R - L) / 2;
    return query(seg[idx].l, L, mid, ql, qr) + query(seg[idx].r, mid + 1, R, ql, qr);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M;
    if (!(cin >> M)) return 0;
    const int MAXC = 1000000000;
    seg.reserve(1 << 20);
    seg.push_back({0, 0, 0}); // dummy index 0
    seg.push_back({0, 0, 0}); // root index 1
    long long c = 0;
    for (int i = 0; i < M; ++i) {
        int op;
        long long x, y;
        cin >> op >> x >> y;
        long long l = x + c, r = y + c;
        if (l > r) swap(l, r);
        if (op == 1) {
            int ans = query(1, 1, MAXC, (int)l, (int)r);
            cout << ans << '\n';
            c = ans;
        } else {
            update(1, 1, MAXC, (int)l, (int)r);
        }
    }
    return 0;
}
