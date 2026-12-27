#include <bits/stdc++.h>
using namespace std;

// Fast IO
inline int read_int() {
    int x = 0, c = getchar(), neg = 0;
    while (c < '0' || c > '9') { if (c == '-') neg = 1; c = getchar(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return neg ? -x : x;
}

// Fenwick Tree for range max query and point update
struct FenwickMax {
    vector<int> bit;
    int n;
    FenwickMax(int sz) : n(sz), bit(sz + 2, 0) {}
    void update(int idx, int val) {
        for (; idx <= n; idx += idx & -idx)
            bit[idx] = max(bit[idx], val);
    }
    int query(int idx) {
        int res = 0;
        for (; idx > 0; idx -= idx & -idx)
            res = max(res, bit[idx]);
        return res;
    }
    void clear() {
        fill(bit.begin(), bit.end(), 0);
    }
};

int main() {
    // For fast output
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    while (cin >> n) {
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        vector<int> l(n + 1), r(n + 1);

        // Compute l[i]: LIS ending at i
        FenwickMax fw(n);
        for (int i = 1; i <= n; ++i) {
            int val = a[i];
            int mx = fw.query(val - 1);
            l[i] = mx + 1;
            fw.update(val, l[i]);
        }

        // Compute r[i]: LIS starting at i
        fw.clear();
        for (int i = n; i >= 1; --i) {
            int val = a[i];
            // For decreasing, map val to n - val + 1
            int idx = n - val + 1;
            int mx = fw.query(idx - 1);
            r[i] = mx + 1;
            fw.update(idx, r[i]);
        }

        int L = *max_element(l.begin() + 1, l.end());
        vector<int> supernums;
        for (int i = 1; i <= n; ++i) {
            if (l[i] + r[i] - 1 == L)
                supernums.push_back(a[i]);
        }
        sort(supernums.begin(), supernums.end());
        supernums.erase(unique(supernums.begin(), supernums.end()), supernums.end());

        cout << supernums.size() << '\n';
        for (size_t i = 0; i < supernums.size(); ++i) {
            if (i) cout << ' ';
            cout << supernums[i];
        }
        cout << '\n';
    }
    return 0;
}
