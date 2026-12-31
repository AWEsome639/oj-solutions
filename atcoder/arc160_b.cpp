#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
static ll isq(ll n){ ll r=(ll)sqrt((double)n); while((r+1)*(r+1)<=n) r++; while(r*r>n) r--; return r; }
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll N; scanf("%lld",&N);
        ll s=isq(N);
        ll ans = s % MOD;
        for(ll b=1;b<=s;b++) ans = (ans + 3*((N/b-1)%MOD))%MOD;
        for(ll b=1;b*b<N;b++){
            ll q=N/b;
            if(q>b) ans = (ans + 6*(((b-1)%MOD)*((q-b)%MOD)%MOD))%MOD;
        }
        ans%=MOD; if(ans<0) ans+=MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
