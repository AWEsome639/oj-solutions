#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

int n;
vector<ll> a;
map<pair<ll, ll>, ll> rem;

ll f(ll x, ll y) {
    if (x > y) swap(x, y);
    if (x == 0 || y == 0) return 0;
    auto key = make_pair(x, y);
    auto it = rem.find(key);
    if (it != rem.end()) return it->second;
    ll ret = INF;
    for (int i = 0; i < n; ++i) {
        if (x >= a[i] && y >= a[i]) {
            ll c = (x / a[i]) * (y / a[i]);
            ll sub = f(x % a[i], y) + f(x - x % a[i], y % a[i]);
            ret = min(ret, sub + c);
        }
    }
    rem[key] = ret;
    return ret;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll h, w;
    cin >> h >> w;
    cin >> n;
    a.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    if (h % a[0] || w % a[0]) {
        cout << -1 << '\n';
        return 0;
    }
    cout << f(h, w) << '\n';
    return 0;
}
