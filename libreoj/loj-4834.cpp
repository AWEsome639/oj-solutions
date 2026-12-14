#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i] >> b[i];

    set<ll, greater<ll>> cand;
    for (ll v : {a[0], b[0]}) {
        for (ll d = 1; d * d <= v; ++d) {
            if (v % d == 0) {
                cand.insert(d);
                cand.insert(v / d);
            }
        }
    }

    for (ll d : cand) {
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (a[i] % d != 0 && b[i] % d != 0) { ok = false; break; }
        }
        if (ok) { cout << d << '\n'; return 0; }
    }
    cout << 1 << '\n';
    return 0;
}
// Time: O(n * sqrt(max V)), Memory: O(n)
