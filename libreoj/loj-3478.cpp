#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll build(int len, int d, int excPos, int f) {
    // len digits: all digit d, except position excPos which is f.
    // excPos = -1 means repdigit.
    ll val = 0;
    for (int i = 0; i < len; ++i) {
        int dig = (i == excPos) ? f : d;
        if (i == 0 && dig == 0) return -1;
        val = val * 10 + dig;
    }
    return val;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int k;
    cin >> s >> k;
    ll x = stoll(s);
    int L = (int)s.size();
    ll ans = LLONG_MAX;

    for (int len = L; len <= L + 1; ++len) {
        // repdigit candidates
        for (int d = 1; d <= 9; ++d) {
            ll v = build(len, d, -1, 0);
            if (v >= x) ans = min(ans, v);
        }
        if (k == 1) {
            // one exceptional digit
            for (int d = 0; d <= 9; ++d) {
                for (int e = 0; e < len; ++e) {
                    for (int f = 0; f <= 9; ++f) {
                        ll v = build(len, d, e, f);
                        if (v >= x) ans = min(ans, v);
                    }
                }
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(100 * len^2), Memory: O(len)
