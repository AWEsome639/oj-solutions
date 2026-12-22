#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int t;
    cin >> t;
    while (t--) {
        ll p, a, b, c;
        cin >> p >> a >> b >> c;
        ll ans = LLONG_MAX;
        for (ll x : {a, b, c}) {
            ll wait = (x - p % x) % x;
            ans = min(ans, wait);
        }
        cout << ans << '\n';
    }
    return 0;
}