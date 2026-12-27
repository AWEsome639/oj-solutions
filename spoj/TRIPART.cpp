#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using Triple = array<ll, 3>;

Triple normalize(Triple t) {
    sort(t.begin(), t.end());
    ll g = 0;
    for (ll v : t) g = std::gcd(g, v);
    if (g > 1) {
        for (ll &v : t) v /= g;
    }
    return t;
}

int solve(ll a, ll b, ll c) {
    Triple start = {a*a, b*b, c*c};
    start = normalize(start);
    set<Triple> seen;
    queue<Triple> q;
    seen.insert(start);
    q.push(start);
    while (!q.empty()) {
        Triple cur = q.front(); q.pop();
        ll x = cur[0], y = cur[1], z = cur[2]; // x <= y <= z
        // median squared length on largest side z: (2x+2y-z)/4
        ll m2 = 2*x + 2*y - z; // after multiplying by 4
        // children (multiplied by 4): {z, 4x, m2} and {z, 4y, m2}
        Triple child1 = {z, 4*x, m2};
        Triple child2 = {z, 4*y, m2};
        child1 = normalize(child1);
        child2 = normalize(child2);
        if (seen.insert(child1).second) q.push(child1);
        if (seen.insert(child2).second) q.push(child2);
    }
    return (int)seen.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    while (N--) {
        ll a, b, c;
        cin >> a >> b >> c;
        cout << solve(a, b, c) << '\n';
    }
    return 0;
}
