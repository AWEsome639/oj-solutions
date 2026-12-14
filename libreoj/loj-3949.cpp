#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007LL;
const ll INV2 = 500000004LL;

struct Entry { ll b, l, r; };

map<ll, Entry> del;

ll arith(ll l, ll r) {
    if (l >= r) return 0;
    ll cnt = (r - l) % MOD;
    ll first = l % MOD;
    ll last = (r - 1) % MOD;
    ll s = (first + last) % MOD;
    s = s * cnt % MOD;
    s = s * INV2 % MOD;
    return s;
}

ll frontierBefore(map<ll, Entry>::iterator it) {
    if (it == del.begin()) return 0;
    auto pr = prev(it);
    if (pr->second.b == 0) return frontierBefore(pr);
    return pr->second.r - 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int U; cin >> U;
    ll S = 0;
    while (U--) {
        ll d, b; cin >> d >> b;
        auto it = del.find(d);
        if (it != del.end()) {
            S = (S - arith(it->second.l, it->second.r) + MOD) % MOD;
            del.erase(it);
        }
        if (b > 0) {
            Entry e; e.b = b; e.l = e.r = 0;
            auto ins = del.insert({d, e}).first;
            ll frontier = frontierBefore(ins);
            for (auto jt = ins; jt != del.end(); ++jt) {
                Entry &e2 = jt->second;
                ll oldl = e2.l, oldr = e2.r;
                ll nl, nr;
                if (jt->first > frontier + 1) { nl = jt->first; nr = nl + e2.b; }
                else { nl = frontier + 1; nr = nl + e2.b; }
                if (nl == oldl && nr == oldr) break;
                S = (S - arith(oldl, oldr) + MOD) % MOD;
                S = (S + arith(nl, nr)) % MOD;
                e2.l = nl; e2.r = nr;
                frontier = nr - 1;
            }
        } else {
            // erased; recompute forward from predecessor
            auto it2 = del.lower_bound(d);
            ll frontier = (it2 == del.begin()) ? 0 : frontierBefore(it2);
            for (auto jt = it2; jt != del.end(); ++jt) {
                Entry &e2 = jt->second;
                ll oldl = e2.l, oldr = e2.r;
                ll nl, nr;
                if (jt->first > frontier + 1) { nl = jt->first; nr = nl + e2.b; }
                else { nl = frontier + 1; nr = nl + e2.b; }
                if (nl == oldl && nr == oldr) break;
                S = (S - arith(oldl, oldr) + MOD) % MOD;
                S = (S + arith(nl, nr)) % MOD;
                e2.l = nl; e2.r = nr;
                frontier = nr - 1;
            }
        }
        cout << S << '\n';
    }
    return 0;
}
// Time: O(U log U), Memory: O(U)
