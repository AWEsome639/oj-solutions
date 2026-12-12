#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> cnt, tag;
    SegTree(int n): n(n), cnt(4*n+4), tag(4*n+4, 0) {}
    void build(int o, int l, int r) {
        cnt[o] = r - l + 1;
        tag[o] = 0;
        if (l == r) return;
        int mid = (l + r) / 2;
        build(o*2, l, mid);
        build(o*2+1, mid+1, r);
    }
    void apply(int o) { tag[o] = 1; cnt[o] = 0; }
    void pushdown(int o) {
        if (tag[o]) { apply(o*2); apply(o*2+1); tag[o] = 0; }
    }
    void zero(int o, int l, int r, int ql, int qr) {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr) { apply(o); return; }
        pushdown(o);
        int mid = (l + r) / 2;
        zero(o*2, l, mid, ql, qr);
        zero(o*2+1, mid+1, r, ql, qr);
        cnt[o] = cnt[o*2] + cnt[o*2+1];
    }
    int query(int o, int l, int r, int ql, int qr) {
        if (ql > r || qr < l) return 0;
        if (ql <= l && r <= qr) return cnt[o];
        pushdown(o);
        int mid = (l + r) / 2;
        return query(o*2, l, mid, ql, qr) + query(o*2+1, mid+1, r, ql, qr);
    }
    void zero(int l, int r) { if (l <= r) zero(1, 1, n, l, r); }
    int query(int l, int r) { if (l > r) return 0; return query(1, 1, n, l, r); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n+1);
        vector<int> first(n+1, 0), last(n+1, 0), cur(n+1, 0);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            if (!first[a[i]]) first[a[i]] = i;
            last[a[i]] = i;
        }
        SegTree seg(n);
        seg.build(1, 1, n);
        multiset<int> pos;
        long long ans = 0;
        for (int R = 1; R <= n; R++) {
            int c = a[R];
            if (R == last[c]) {
                if (cur[c]) pos.erase(pos.find(cur[c]));
                seg.zero(first[c]+1, last[c]);
            } else {
                if (cur[c]) pos.erase(pos.find(cur[c]));
                cur[c] = R;
                pos.insert(R);
            }
            int maxl = pos.empty() ? 0 : *pos.rbegin();
            ans += seg.query(maxl+1, R);
        }
        cout << ans << '\n';
    }
    return 0;
}
