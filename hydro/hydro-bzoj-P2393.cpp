#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<ll> minimalSet;
static ll mygcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
static ll countUpTo(ll N) {
    if (N <= 0) return 0;
    ll ans = 0;
    int M = (int)minimalSet.size();
    function<void(int,ll,int)> dfs = [&](int start, ll lcm, int sign) {
        for (int i = start; i < M; i++) {
            ll l = minimalSet[i];
            if (l > N) break;
            ll g = mygcd(lcm, l);
            ll q = lcm / g;
            if (q > N / l) continue;
            ll nl = q * l;
            ans += sign * (N / nl);
            dfs(i + 1, nl, -sign);
        }
    };
    dfs(0, 1, 1);
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll L, R;
    if (!(cin >> L >> R)) return 0;
    vector<ll> all;
    queue<ll> q;
    q.push(0);
    while (!q.empty()) {
        ll x = q.front(); q.pop();
        for (int d : {2, 9}) {
            if (x > (R - d) / 10) continue;
            ll nx = x * 10 + d;
            if (nx >= 1 && nx <= R) {
                all.push_back(nx);
                q.push(nx);
            }
        }
    }
    sort(all.begin(), all.end());
    for (ll x : all) {
        bool divisible = false;
        for (ll m : minimalSet) {
            if (x % m == 0) { divisible = true; break; }
        }
        if (!divisible) minimalSet.push_back(x);
    }
    ll ans = countUpTo(R) - countUpTo(L - 1);
    cout << ans << "\n";
    return 0;
}
