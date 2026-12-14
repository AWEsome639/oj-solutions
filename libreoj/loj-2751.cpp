#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = 1e18;
map<pair<ll,ll>,ll> f, g;

ll dfs1(ll n, ll m) {
    if (n == 0 || m == 0) return 0;
    if (n < m) swap(n, m);
    pair<ll,ll> key = {n, m};
    if (f.count(key)) return f[key];
    ll ans;
    if (n >= 2 * m) {
        ans = dfs1(n % (2 * m), m) + n / (2 * m);
        if (!(m & 1)) {
            ll cur = dfs1(n % (m / 2) + m / 2 * 3, m) + n / (2 * m) + (n % (2 * m)) / (m / 2);
            ans = min(ans, cur);
        }
    } else {
        ans = INF;
        if (!(n & 1)) ans = min(ans, dfs1(n, m - n / 2) + 1);
        if (!(m & 1)) ans = min(ans, dfs1(m, n - m / 2) + 1);
    }
    return f[key] = ans;
}

ll dfs2(ll n, ll m) {
    if (n == 0 || m == 0) return 0;
    if (n < m) swap(n, m);
    pair<ll,ll> key = {n, m};
    if (g.count(key)) return g[key];
    ll ans;
    if (n >= 2 * m) {
        if (m & 1) {
            ans = dfs2(n % (2 * m), m) + n / (2 * m);
        } else {
            ll t = n / (m / 2) - 3;
            ans = dfs2(n - (m / 2) * t, m) + t;
        }
    } else {
        ans = -INF;
        if (!(n & 1)) ans = max(ans, dfs2(n, m - n / 2) + 1);
        if (!(m & 1)) ans = max(ans, dfs2(m, n - m / 2) + 1);
    }
    return g[key] = ans;
}

int main() {
    ll n, m;
    scanf("%lld%lld", &n, &m);
    printf("%lld %lld\n", dfs1(n, m), dfs2(n, m));
    return 0;
}
// Time: O(number of memoized states), Memory: O(states)
