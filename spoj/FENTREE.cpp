#include <bits/stdc++.h>
// Fenwick Tree (Binary Indexed Tree) for range sum and point update
// Fast IO for large N, Q

using namespace std;

typedef long long ll;

// Fenwick Tree implementation (1-based)
struct Fenwick {
    int n;
    vector<ll> bit;
    Fenwick(int _n) : n(_n), bit(_n + 2, 0) {}
    // add x to index i (1-based)
    void add(int i, ll x) {
        while (i <= n) {
            bit[i] += x;
            i += i & -i;
        }
    }
    // sum of [1..i]
    ll sum(int i) const {
        ll res = 0;
        while (i > 0) {
            res += bit[i];
            i -= i & -i;
        }
        return res;
    }
    // sum of [l..r]
    ll range(int l, int r) const {
        return sum(r) - sum(l - 1);
    }
};

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    Fenwick bit(N);
    for (int i = 1; i <= N; ++i) {
        ll a;
        cin >> a;
        bit.add(i, a);
    }
    int Q;
    cin >> Q;
    string op;
    for (int q = 0; q < Q; ++q) {
        cin >> op;
        if (op[0] == 'q') {
            int l, r;
            cin >> l >> r;
            cout << bit.range(l, r) << '\n';
        } else if (op[0] == 'u') {
            int i;
            ll x;
            cin >> i >> x;
            bit.add(i, x);
        }
    }
    return 0;
}
