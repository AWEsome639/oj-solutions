#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N, A, B, C, D;
    cin >> N >> A >> B >> C >> D;

    auto ceilDiv = [](ll x, ll y) -> ll {
        if (x <= 0) return 0;
        return (x + y - 1) / y;
    };

    ll ans = LLONG_MAX;
    if (B * C <= D * A) {
        // store 1 is cheaper per flower: enumerate store-2 bundles (< A)
        for (ll b = 0; b <= A; b++) {
            ll rem = N - b * C;
            ll a = ceilDiv(rem, A);
            ans = min(ans, b * D + a * B);
        }
    } else {
        // store 2 is cheaper: enumerate store-1 bundles (< C)
        for (ll a = 0; a <= C; a++) {
            ll rem = N - a * A;
            ll b = ceilDiv(rem, C);
            ans = min(ans, a * B + b * D);
        }
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(max(A,C)), Memory: O(1)
