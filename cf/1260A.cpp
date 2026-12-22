#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int t; cin >> t;
    while (t--) {
        int c; ll sum;
        cin >> c >> sum;
        ll x = sum / c, r = sum % c;
        // r radiators get x+1, the rest get x
        ll ans = r * (x + 1) * (x + 1) + (c - r) * x * x;
        cout << ans << '\n';
    }
    return 0;
}