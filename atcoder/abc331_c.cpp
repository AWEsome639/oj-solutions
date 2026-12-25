#include <bits/stdc++.h>
using namespace std;

// Fenwick Tree (Binary Indexed Tree) for sum queries
struct FenwickTree {
    vector<long long> bit;
    int n;
    FenwickTree(int size) : n(size), bit(size + 2, 0) {}
    // add value x at position i
    void add(int i, long long x) {
        for (; i <= n; i += i & -i) bit[i] += x;
    }
    // sum of [1, i]
    long long sum(int i) const {
        long long res = 0;
        for (; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
    // sum of [l, r]
    long long range_sum(int l, int r) const {
        return sum(r) - sum(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> A(N);
    int MAX_A = 1000000;
    for (int i = 0; i < N; ++i) cin >> A[i];

    FenwickTree ft(MAX_A);

    // Build Fenwick Tree: for each value, add it at its position
    for (int i = 0; i < N; ++i) {
        ft.add(A[i], A[i]);
    }

    vector<long long> ans(N);
    for (int i = 0; i < N; ++i) {
        // sum of all elements greater than A[i] is sum over (A[i]+1..MAX_A)
        ans[i] = ft.range_sum(A[i] + 1, MAX_A);
    }

    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
