#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static ll gcdll(ll a, ll b) {
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

int main() {
    ll N;
    if (scanf("%lld", &N) != 1) return 0;
    if (N <= 0 || (N & 1)) return 0;
    ll M = N / 2;

    /* factor M and generate all divisors */
    vector<ll> divs;
    ll tmp = M;
    vector<pair<ll, int> > fac;
    for (ll p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            int e = 0;
            while (tmp % p == 0) { tmp /= p; ++e; }
            fac.push_back(make_pair(p, e));
        }
    }
    if (tmp > 1) fac.push_back(make_pair(tmp, 1));
    divs.push_back(1);
    for (size_t i = 0; i < fac.size(); ++i) {
        ll p = fac[i].first;
        int e = fac[i].second;
        size_t cur = divs.size();
        ll mul = 1;
        for (int j = 1; j <= e; ++j) {
            mul *= p;
            for (size_t t = 0; t < cur; ++t) divs.push_back(divs[t] * mul);
        }
    }
    sort(divs.begin(), divs.end());
    divs.erase(unique(divs.begin(), divs.end()), divs.end());

    vector<array<ll, 3> > ans;
    for (size_t i = 0; i < divs.size(); ++i) {
        ll m = divs[i];
        if (m * m >= M) continue;           /* need m(m+n) | M with n>=1 */
        ll T = M / m;
        /* t = m+n, m < t < 2m, t | T, gcd(m,t)=1, t odd */
        vector<ll>::iterator it = upper_bound(divs.begin(), divs.end(), m);
        for (; it != divs.end() && *it < 2 * m; ++it) {
            ll t = *it;
            if (T % t != 0) continue;
            if ((t & 1) == 0) continue;
            if (gcdll(m, t) != 1) continue;
            ll n = t - m;
            ll k = T / t;
            ll a0 = m * m - n * n;
            ll b0 = 2 * m * n;
            ll c0 = m * m + n * n;
            if (a0 > b0) swap(a0, b0);
            array<ll, 3> tri;
            tri[0] = k * a0; tri[1] = k * b0; tri[2] = k * c0;
            ans.push_back(tri);
        }
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    for (size_t i = 0; i < ans.size(); ++i)
        printf("%lld %lld %lld\n", ans[i][0], ans[i][1], ans[i][2]);
    return 0;
}
// Time: O(sqrt(N) + tau(N) * log tau(N)), Memory: O(tau(N))
