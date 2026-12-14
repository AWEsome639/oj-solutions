#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

struct BIT {
    int n;
    vector<long long> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) {
            t[i] = (t[i] + v) % MOD;
        }
    }
    long long sum(int i) {
        long long r = 0;
        for (; i > 0; i -= i & -i) r = (r + t[i]) % MOD;
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n + 1), r(n + 1);
    r[0] = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        r[i] = (r[i - 1] + a[i]) % MOD;
    }

    vector<long long> vals = r;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();

    auto pos = [&](long long x) {
        return int(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
    };

    BIT bit[2] = {BIT(m), BIT(m)};
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    bit[0].add(pos(r[0]), dp[0]);

    for (int i = 1; i <= n; ++i) {
        int p = pos(r[i]);
        int par = (int)(r[i] & 1LL);
        long long same = bit[par].sum(p);
        long long oppAll = bit[par ^ 1].sum(m);
        long long oppLe = bit[par ^ 1].sum(p);
        long long opp = (oppAll - oppLe + MOD) % MOD;
        dp[i] = (same + opp) % MOD;
        bit[par].add(p, dp[i]);
    }

    cout << dp[n] << '\n';
    return 0;
}
// Time: O(n log n), Memory: O(n)
