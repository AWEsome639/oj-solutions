#include <bits/stdc++.h>
using namespace std;

// Fenwick Tree (Binary Indexed Tree) for range maximum query
struct BIT {
    vector<int> tree;
    int n;
    BIT(int sz) : n(sz), tree(sz + 2, 0) {}
    void update(int idx, int val) {
        for (++idx; idx <= n + 1; idx += idx & -idx)
            tree[idx] = max(tree[idx], val);
    }
    int query(int idx) {
        int res = 0;
        for (++idx; idx > 0; idx -= idx & -idx)
            res = max(res, tree[idx]);
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> A(N), B(N), pos(N + 1);
        for (int i = 0; i < N; ++i) {
            cin >> A[i];
        }
        for (int i = 0; i < N; ++i) {
            cin >> B[i];
            pos[B[i]] = i;
        }
        vector<int> seq(N);
        for (int i = 0; i < N; ++i) {
            seq[i] = pos[A[i]];
        }
        // Find LIS of seq
        BIT bit(N);
        int ans = 0;
        for (int i = 0; i < N; ++i) {
            int len = bit.query(seq[i] - 1) + 1;
            bit.update(seq[i], len);
            if (len > ans) ans = len;
        }
        cout << ans << '\n';
    }
    return 0;
}
