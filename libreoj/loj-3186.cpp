#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static set<ll> res;
static void gen(ll rem, ll minf, ll total) {
    if (rem >= minf && rem >= 2) res.insert(total + rem - 1);
    for (ll d = minf; d * d <= rem; d++)
        if (rem % d == 0) gen(rem / d, d, total + d - 1);
}
int main() {
    ll n;
    if (!(cin >> n)) return 0;
    if (n == 1) { cout << "1\n0\n"; return 0; }
    gen(n, 2, 0);
    cout << res.size() << "\n";
    bool first = true;
    for (set<ll>::iterator it = res.begin(); it != res.end(); ++it) {
        if (!first) cout << " ";
        first = false;
        cout << *it;
    }
    cout << "\n";
    return 0;
}
