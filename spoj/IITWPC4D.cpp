#include <bits/stdc++.h>
using namespace std;
struct BIT {
    int n;
    vector<int> t;
    BIT(int n_) : n(n_), t(n_ + 1, 0) {}
    void buildOnes() {
        for (int i = 1; i <= n; ++i) t[i] = i & -i;
    }
    void add(int x, int v) { for (; x <= n; x += x & -x) t[x] += v; }
    int kth(int k) const {
        int pos = 0;
        int step = 1;
        while ((step << 1) <= n) step <<= 1;
        for (; step; step >>= 1) {
            int nxt = pos + step;
            if (nxt <= n && t[nxt] < k) { pos = nxt; k -= t[nxt]; }
        }
        return pos + 1;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        cout << "Test : " << tc << '\n';
        int n;
        cin >> n;
        vector<long long> A(n);
        for (int i = 0; i < n; ++i) cin >> A[i];
        BIT bit(n);
        bit.buildOnes();
        vector<int> H(n, 0);
        bool ok = true;
        for (int i = n; i >= 1; --i) {
            long long a = A[i - 1];
            if (a < 0 || a >= i) { ok = false; break; }
            int rankFromSmallest = (int)(i - a);
            int pos = bit.kth(rankFromSmallest);
            H[i - 1] = pos;
            bit.add(pos, -1);
        }
        if (!ok) { cout << -1 << '\n'; continue; }
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << H[i];
        }
        cout << '\n';
    }
    return 0;
}
