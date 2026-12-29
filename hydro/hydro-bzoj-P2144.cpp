#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct State { ll base, x, y; };
static State jumpState(State s, ll k) {
    while (k > 0 && s.x != s.y) {
        if (s.x < s.y) {
            ll t = (s.y - 1) / s.x;
            if (t > k) t = k;
            s.base += t * s.x;
            s.y -= t * s.x;
            k -= t;
        } else {
            ll t = (s.x - 1) / s.y;
            if (t > k) t = k;
            s.x -= t * s.y;
            k -= t;
        }
    }
    return s;
}
static ll depthToRoot(State s) {
    ll d = 0;
    while (s.x != s.y) {
        if (s.x < s.y) {
            ll t = (s.y - 1) / s.x;
            s.base += t * s.x;
            s.y -= t * s.x;
            d += t;
        } else {
            ll t = (s.x - 1) / s.y;
            s.x -= t * s.y;
            d += t;
        }
    }
    return d;
}
static State makeState(ll a, ll b, ll c) {
    ll v[3] = {a, b, c};
    sort(v, v + 3);
    return {v[0], v[1] - v[0], v[2] - v[1]};
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, b, c, x, y, z;
    if (!(cin >> a >> b >> c >> x >> y >> z)) return 0;
    State s1 = makeState(a, b, c);
    State s2 = makeState(x, y, z);
    State r1 = jumpState(s1, (ll)4e18);
    // compute root and depth separately
    ll d1 = depthToRoot(s1);
    ll d2 = depthToRoot(s2);
    State root1 = jumpState(s1, d1);
    State root2 = jumpState(s2, d2);
    if (root1.base != root2.base || root1.x != root2.x || root1.y != root2.y) {
        cout << "NO\n";
        return 0;
    }
    ll diff = 0;
    if (d1 > d2) { s1 = jumpState(s1, d1 - d2); diff = d1 - d2; d1 = d2; }
    else if (d2 > d1) { s2 = jumpState(s2, d2 - d1); diff = d2 - d1; d2 = d1; }
    ll h = d1; // equal depth from root
    ll lo = 0, hi = h;
    while (lo < hi) {
        ll mid = (lo + hi) >> 1;
        State t1 = jumpState(s1, mid);
        State t2 = jumpState(s2, mid);
        if (t1.base == t2.base && t1.x == t2.x && t1.y == t2.y) hi = mid;
        else lo = mid + 1;
    }
    ll meet = lo;
    cout << "YES\n" << diff + 2 * meet << "\n";
    return 0;
}
