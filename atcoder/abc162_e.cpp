#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
ll pw(ll a,ll e){ ll r=1; a%=MOD; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1;} return r; }
int main(){
    int N,K;
    if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<ll> ex(K+1,0);
    ll ans=0;
    for(int g=K;g>=1;g--){
        ll c=pw(K/g,N);
        for(int m=2*g;m<=K;m+=g){ c=(c-ex[m]+MOD)%MOD; }
        ex[g]=c;
        ans=(ans+(ll)g%MOD*c)%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
