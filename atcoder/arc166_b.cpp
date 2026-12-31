#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll lgcd(ll x,ll y){ while(y){ ll t=x%y; x=y; y=t; } return x; }
int main(){
    ll N,a,b,c;
    if(scanf("%lld %lld %lld %lld",&N,&a,&b,&c)!=4) return 0;
    vector<ll> A(N);
    for(ll i=0;i<N;i++) scanf("%lld",&A[i]);
    ll lc[8];
    lc[0]=1; lc[1]=a; lc[2]=b; lc[4]=c;
    lc[3]=a/lgcd(a,b)*b; lc[5]=a/lgcd(a,c)*c; lc[6]=b/lgcd(b,c)*c;
    lc[7]=lc[3]/lgcd(lc[3],c)*c;
    const ll INF = (ll)4e18;
    ll dp[8];
    for(int m=0;m<8;m++) dp[m]=INF;
    dp[0]=0;
    for(ll i=0;i<N;i++){
        ll cost[8];
        cost[0]=0;
        for(int m=1;m<8;m++){ ll L=lc[m]; cost[m] = (L - A[i]%L)%L; }
        ll ndp[8];
        for(int m=0;m<8;m++) ndp[m]=dp[m];
        for(int mask=7;mask>=1;mask--){
            for(int sub=mask;sub;sub=(sub-1)&mask){
                int rest = mask^sub;
                if(dp[rest]>=INF) continue;
                ll cand = dp[rest] + cost[sub];
                if(cand<ndp[mask]) ndp[mask]=cand;
            }
        }
        for(int m=0;m<8;m++) dp[m]=ndp[m];
    }
    printf("%lld\n", dp[7]);
    return 0;
}
