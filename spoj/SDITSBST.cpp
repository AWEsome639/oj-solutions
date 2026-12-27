#include <bits/stdc++.h>
using namespace std;

// Fenwick Tree (Binary Indexed Tree) for point add, prefix sum
struct Fenwick {
    vector<int> bit;
    int n;
    Fenwick(int n_) : n(n_), bit(n_ + 2, 0) {}
    void add(int i, int v) {
        for (++i; i <= n; i += i & -i) bit[i] += v;
    }
    int sum(int i) { // sum [0, i]
        int res = 0;
        for (++i; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
    int range(int l, int r) { // sum [l, r]
        return sum(r) - sum(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;
    vector<pair<int, long long>> ops(Q);
    vector<long long> xs;
    for (int i = 0; i < Q; ++i) {
        int t;
        long long x;
        cin >> t >> x;
        ops[i] = {t, x};
        if (t == 1) xs.push_back(x);
    }

    // Coordinate compression
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int N = xs.size();

    // Map x to compressed index
    auto get_idx = [&](long long x) {
        auto it = lower_bound(xs.begin(), xs.end(), x);
        if (it == xs.end() || *it != x) return -1;
        return int(it - xs.begin());
    };

    Fenwick bit(N);
    vector<int> inserted(N, 0);
    int total = 0;

    for (auto &op : ops) {
        int t = op.first;
        long long x = op.second;
        if (t == 1) {
            int idx = get_idx(x);
            if (idx != -1) {
                bit.add(idx, 1);
                inserted[idx] = 1;
                ++total;
            }
        } else {
            int idx = get_idx(x);
            if (idx == -1 || !inserted[idx]) {
                cout << "Data tidak ada\n";
            } else {
                // rank(x) = idx (0-based), prefix_sum(idx-1) = count of < x
                int cnt_less = (idx == 0 ? 0 : bit.sum(idx - 1));
                int ans = total - cnt_less;
                cout << ans << '\n';
            }
        }
    }
    return 0;
}
