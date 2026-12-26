#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD=1000000007LL;
static ll modpow(ll a,ll e){
    ll r=1;
    while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; }
    return r;
}
int main(){
    vector<array<int,4>> qs;
    int N,A,B,D;
    int maxV=0;
    while(scanf("%d %d %d %d",&N,&A,&B,&D)==4){
        qs.push_back({N,A,B,D});
        maxV=max(maxV,max(N,B));
    }
    vector<ll> fact(maxV+1), invfact(maxV+1);
    fact[0]=1;
    for(int i=1;i<=maxV;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[maxV]=modpow(fact[maxV],MOD-2);
    for(int i=maxV;i>=1;i--) invfact[i-1]=invfact[i]*i%MOD;
    auto C=[&](int n,int k)->ll{
        if(k<0||k>n) return 0;
        return fact[n]*invfact[k]%MOD*invfact[n-k]%MOD;
    };
    for(auto &q: qs){
        int n=q[0],a=q[1],b=q[2],d=q[3];
        ll ans=C(n,a)*modpow(C(b,d),a)%MOD;
        printf("%lld\n",ans);
    }
    return 0;
}
