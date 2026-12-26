#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    multiset<ll> ms;
    ll ans = 0;
    for (int day = 0; day < n; day++) {
        int k;
        scanf("%d", &k);
        for (int i = 0; i < k; i++) {
            ll x;
            scanf("%lld", &x);
            ms.insert(x);
        }
        if (ms.size() >= 2) {
            multiset<ll>::iterator itMax = prev(ms.end());
            ll mx = *itMax;
            ms.erase(itMax);
            multiset<ll>::iterator itMin = ms.begin();
            ll mn = *itMin;
            ms.erase(itMin);
            ans += mx - mn;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
