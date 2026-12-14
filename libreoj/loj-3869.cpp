#include <bits/stdc++.h>
using namespace std;

struct FenwickMax {
    int n;
    vector<long long> t;
    FenwickMax(int n) : n(n), t(n + 1, LLONG_MIN) {}
    void update(int i, long long v) {
        for (; i <= n; i += i & -i) t[i] = max(t[i], v);
    }
    long long query(int i) {
        long long r = LLONG_MIN;
        for (; i > 0; i -= i & -i) r = max(r, t[i]);
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n + 1), S(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        S[i] = S[i - 1] + a[i];
    }

    if (S[n] < 0) {
        cout << -1 << '\n';
        return 0;
    }

    vector<long long> vals = S;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    auto pos = [&](long long x) {
        return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
    };

    FenwickMax bit(m);
    bit.update(pos(S[0]), 0);
    long long ans = LLONG_MIN;
    for (int i = 1; i <= n; ++i) {
        long long best = bit.query(pos(S[i]));
        if (best != LLONG_MIN) {
            best += 1;
            bit.update(pos(S[i]), best);
            if (i == n) ans = best;
        }
    }

    if (ans == LLONG_MIN) cout << -1 << '\n';
    else cout << n - ans << '\n';
    return 0;
}
// Time: O(n log n), Memory: O(n)
