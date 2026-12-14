#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll M, F;
int n, cnt;
struct Food { ll cst, kep; };
vector<Food> fo;

ll cost(ll t) {
    __int128 res = 0;
    for (int i = 1; i <= cnt; i++) {
        if (t > fo[i].kep) {
            res += (__int128)fo[i].cst * fo[i].kep;
            t -= fo[i].kep;
        } else {
            res += (__int128)fo[i].cst * t;
            if (res > (__int128)4e18) return -1;
            return (ll)res;
        }
    }
    return -1; // cannot cover that many days
}

ll calcd(ll pm, ll minPrice) {
    ll l = 0, r = pm / minPrice;
    while (l < r) {
        ll mid = (l + r + 1) / 2;
        ll y = cost(mid);
        if (y == -1 || y > pm) r = mid - 1;
        else l = mid;
    }
    return l;
}

ll calct(ll r, ll minPrice) {
    ll rest = M - r * F;
    if (rest < 0) return 0;
    ll pm = rest / r;
    ll k = calcd(pm, minPrice);
    if (k == 0) return 0;
    ll c1 = cost(k);
    ll c2 = cost(k + 1);
    if (c2 == -1) return r * k;
    ll left = rest - r * c1;
    return r * k + left / (c2 - c1);
}

int main() {
    scanf("%lld %lld %d", &M, &F, &n);
    vector<Food> tp(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &tp[i].cst, &tp[i].kep);
    sort(tp.begin(), tp.end(), [](const Food &a, const Food &b) {
        return a.kep < b.kep;
    });
    fo.resize(n + 2);
    fo[0].kep = -1;
    cnt = 0;
    for (int i = 0; i < n; i++) {
        while (cnt > 0 && tp[i].cst < fo[cnt].cst) cnt--;
        fo[++cnt] = tp[i];
    }
    for (int i = cnt; i >= 1; i--) fo[i].kep -= fo[i - 1].kep;
    if (cnt == 0) { printf("0\n"); return 0; }
    ll minPrice = fo[1].cst;
    if (M < F) { printf("0\n"); return 0; }
    ll l = 1, r = M / F + 1;
    while (r - l > 5) {
        ll x1 = l + (r - l) / 3;
        ll x2 = l + (r - l) * 2 / 3;
        ll y1 = calct(x1, minPrice);
        ll y2 = calct(x2, minPrice);
        if (y1 < y2) l = x1; else r = x2;
    }
    ll ans = 0;
    for (ll i = l; i <= r; i++) ans = max(ans, calct(i, minPrice));
    printf("%lld\n", ans);
    return 0;
}
// Time: O(log(M/F) * log M * N), Memory: O(N)
