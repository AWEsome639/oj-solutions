// LOJ 3737 [LNOI2022] eat.
// Pick for each food either multiply by a_i or add b_i. Start weight 1.
// Maximize the real weight, then take mod 1e9+7.
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007;

int n;
vector<ll> a, b;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    a.resize(n);
    b.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    // base weight after adding every a_i == 1 food.
    ll s = 1;
    for (int i = 0; i < n; ++i) {
        if (a[i] == 1) s += b[i];
    }

    // At most one a_i > 1 food is added. id = -1 placeholder: all multiplied.
    int id = -1;  // -1 means placeholder (a=1, b=0)
    ll aid = 1, bid = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] == 1) continue;
        // adding i beats adding id: (s+b_i)*aid > (s+bid)*a_i
        if ((s + b[i]) * aid > (s + bid) * a[i]) {
            id = i;
            aid = a[i];
            bid = b[i];
        }
    }

    ll ans = (s + bid) % MOD;
    for (int i = 0; i < n; ++i) {
        if (i == id) continue;
        ans = ans * (a[i] % MOD) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
