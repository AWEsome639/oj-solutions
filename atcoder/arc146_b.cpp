#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll minUp(ll a, ll cand){
    ll y = a;
    for (int b = 30; b >= 0; --b) {
        if (!((cand >> b) & 1LL)) continue;
        if ((y >> b) & 1LL) continue;
        y = ((y >> b) << b) + (1LL << b);
    }
    return y - a;
}
int main(){
    int n, k; ll m;
    if (scanf("%d %lld %d", &n, &m, &k) != 3) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    ll ans = 0;
    for (int b = 30; b >= 0; --b) {
        ll cand = ans | (1LL << b);
        vector<ll> c(n);
        for (int i = 0; i < n; ++i) c[i] = minUp(a[i], cand);
        nth_element(c.begin(), c.begin() + (k - 1), c.end());
        ll s = 0;
        for (int i = 0; i < k; ++i) s += c[i];
        if (s <= m) ans = cand;
    }
    printf("%lld\n", ans);
    return 0;
}
