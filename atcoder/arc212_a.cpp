#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
ll md(ll x){ x%=MOD; if(x<0) x+=MOD; return x; }
int main(){
    ll K; if(scanf("%lld",&K)!=1) return 0;
    ll ans=0;
    for(ll T=0;T<=K-1;T++){
        ll F=0;
        ll m1max = min(T, K-4);
        for(ll m1=2;m1<=m1max;m1++){
            ll s = K-m1;
            ll L = max(2LL, s-T), U = min(T, s-2);
            if(L>U) continue;
            ll cnt = U-L+1;
            ll S1 = (U*(U+1)/2 - (L-1)*L/2) - cnt;          // sum (m-1)
            ll S2 = U*(U+1)*(2*U+1)/6 - (L-1)*L*(2*L-1)/6;  // sum m^2
            // G = sum (m-1)*(s-m-1) = s*S1 - S2 + cnt
            ll G = md( md(s%MOD) * S1 % MOD - md(S2) + cnt );
            F = (F + md(m1-1) * G) % MOD;
        }
        ans = (ans + F) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
