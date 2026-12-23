#include <bits/stdc++.h>
using namespace std;

// Fenwick Tree (Binary Indexed Tree) for range sum queries
struct BIT {
    vector<int> bit;
    int n;
    BIT(int n_) : n(n_), bit(n_ + 2, 0) {}
    void add(int i, int x) {
        for (; i <= n; i += i & -i) bit[i] += x;
    }
    int sum(int i) {
        int res = 0;
        for (; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
    int range(int l, int r) { // sum [l, r]
        return sum(r) - sum(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        cin >> N;
        string s;
        cin >> s;
        int M;
        cin >> M;

        // We only need to track mismatches between s[i] and s[N-1-i] for i in [0, (N-1)/2]
        int half = N / 2;
        vector<int> mismatch(half, 0);
        int mismatch_cnt = 0;
        for (int i = 0; i < half; ++i) {
            if (s[i] != s[N - 1 - i]) {
                mismatch[i] = 1;
                ++mismatch_cnt;
            }
        }

        cout << "Case " << tc << ":\n";
        for (int q = 0; q < M; ++q) {
            int idx;
            char x;
            cin >> idx >> x;
            --idx; // 0-based

            int opp = N - 1 - idx;
            if (idx == opp) {
                // Middle character in odd length, doesn't affect palindrome property
                s[idx] = x;
            } else {
                int i = min(idx, opp);
                // Before update
                int before = (s[i] != s[N - 1 - i]);
                // Update
                s[idx] = x;
                // After update
                int after = (s[i] != s[N - 1 - i]);
                if (before != after) {
                    if (after) ++mismatch_cnt;
                    else --mismatch_cnt;
                }
            }
            cout << (mismatch_cnt == 0 ? "YES" : "NO") << '\n';
        }
    }
    return 0;
}
