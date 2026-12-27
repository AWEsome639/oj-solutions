#include <bits/stdc++.h>
using namespace std;

// Fenwick Tree (Binary Indexed Tree) for sum queries and point updates
struct BIT {
    vector<long long> tree;
    int n;
    BIT(int n): n(n), tree(n+2, 0) {}
    void add(int x, long long v) {
        for (; x <= n; x += x & -x) tree[x] += v;
    }
    long long sum(int x) {
        long long res = 0;
        for (; x > 0; x -= x & -x) res += tree[x];
        return res;
    }
    // sum of [l, r]
    long long range(int l, int r) {
        return sum(r) - sum(l-1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n+1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // left_greater[j]: number of i < j with a[i] > a[j]
    vector<long long> left_greater(n+1, 0);
    BIT bit1(n);
    for (int j = 1; j <= n; ++j) {
        // count of numbers > a[j] before j
        left_greater[j] = bit1.range(a[j]+1, n);
        bit1.add(a[j], 1);
    }

    // right_less[j]: number of k > j with a[k] < a[j]
    vector<long long> right_less(n+1, 0);
    BIT bit2(n);
    for (int j = n; j >= 1; --j) {
        // count of numbers < a[j] after j
        right_less[j] = bit2.range(1, a[j]-1);
        bit2.add(a[j], 1);
    }

    // total triples: sum over j of left_greater[j] * right_less[j]
    long long ans = 0;
    for (int j = 1; j <= n; ++j) {
        ans += left_greater[j] * right_less[j];
    }
    cout << ans << '\n';
    return 0;
}
