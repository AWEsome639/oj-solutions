#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static ll gcdll(ll a, ll b){ while(b){ ll t=a%b; a=b; b=t; } return a; }

int main(){
    ll A, B;
    if(scanf("%lld %lld", &A, &B) != 2) return 0;
    ll a = max(A, B), b = min(A, B);
    ll d = a - b;
    if(d == 0){ printf("1\n"); return 0; }
    vector<ll> primes;
    {
        ll t = d;
        for(ll p = 2; p * p <= t; ++p){
            if(t % p == 0){ primes.push_back(p); while(t % p == 0) t /= p; }
        }
        if(t > 1) primes.push_back(t);
    }
    ll ans = 0;
    while(a >= d + 1){
        ll g = gcdll(a, d);      /* == gcd(a,b) since b = a-d */
        ll m = a / g, t = d / g; /* gcd(m,t) == 1 */
        ll km = LLONG_MAX / 4;   /* first j>=1 with gcd(m-j,t) > 1 */
        for(size_t i = 0; i < primes.size(); ++i){
            ll p = primes[i];
            if(t % p) continue;
            ll r = m % p;
            if(r == 0) r = p;
            if(r < km) km = r;
        }
        ll c2 = m - t;                 /* steps needed to reach a == d */
        ll s = min(km, c2);
        ans += s;
        a -= s * g;
        if(s == c2) break;
    }
    printf("%lld\n", ans);
    return 0;
}
