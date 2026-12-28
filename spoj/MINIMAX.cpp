#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct SegTree {
    int n;
    vector<int> tree;
    SegTree(int sz) {
        n = 1;
        while (n < sz) n <<= 1;
        tree.assign(2 * n, INF);
    }
    void update(int pos, int val) {
        pos += n - 1;
        tree[pos] = min(tree[pos], val);
        pos >>= 1;
        while (pos) {
            tree[pos] = min(tree[pos << 1], tree[pos << 1 | 1]);
            pos >>= 1;
        }
    }
    int query(int l, int r) {
        l += n - 1;
        r += n - 1;
        int res = INF;
        while (l <= r) {
            if (l & 1) res = min(res, tree[l++]);
            if (!(r & 1)) res = min(res, tree[r--]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> dp(n + 1, INF);
        dp[1] = 0;
        SegTree seg(n);
        seg.update(1, 0);

        for (int i = 0; i < m; ++i) {
            int l, r;
            cin >> l >> r;
            int best = seg.query(l, r - 1);
            if (best != INF) {
                int cand = best + 1;
                if (cand < dp[r]) {
                    dp[r] = cand;
                    seg.update(r, cand);
                }
            }
        }
        cout << dp[n] << '\n';
    }
    return 0;
}
