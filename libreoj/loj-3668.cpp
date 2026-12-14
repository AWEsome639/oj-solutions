#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<ll> P(N + 1, 0);
    unordered_set<ll> ps;
    ps.reserve(N * 2);
    for (int i = 1; i <= N; ++i) {
        ll x; cin >> x;
        P[i] = P[i-1] + x;
        ps.insert(P[i]);
    }
    ll S = P[N];
    int Q;
    cin >> Q;
    while (Q--) {
        ll q;
        cin >> q;
        if (q == 0 || S % q != 0) {
            cout << -1 << '\n';
            continue;
        }
        ll M = S / q;
        int cnt = 0;
        if (M <= N) {
            for (ll x = q; x <= S; x += q)
                if (ps.count(x)) ++cnt;
        } else {
            for (int i = 1; i <= N; ++i)
                if (P[i] % q == 0) ++cnt;
        }
        ll ans = (ll)N + M - 2LL * cnt;
        cout << ans << '\n';
    }
    return 0;
}
// Time: O(N + Q * min(N, S/q) amortized), Memory: O(N)
