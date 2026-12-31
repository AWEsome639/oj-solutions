#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 20101009LL;
static const int MAXK = 10000000;
static int f[MAXK+1];
static bool comp[MAXK+1];
static inline ll S(ll x){ return (x%MOD)*((x+1)%MOD)%MOD*10050505LL%MOD; }
int main(){
    ll N,M;
    if(scanf("%lld %lld",&N,&M)!=2) return 0;
    int K = (int)(N<M?N:M);
    for(int i=0;i<=K;i++) f[i]=i%MOD;
    if(K>=1) f[1]=1;
    for(int p=2;p<=K;p++){
        if(comp[p]) continue;
        ll mul = ((1LL - p) % MOD + MOD) % MOD;
        for(int m=p;m<=K;m+=p) f[m] = (ll)f[m]*mul%MOD;
        for(ll m=(ll)p*p;m<=K;m+=p) comp[(int)m]=true;
    }
    ll ans=0;
    for(int k=1;k<=K;k++){
        ll a=S(N/k), b=S(M/k);
        ans = (ans + (ll)f[k]*a%MOD*b)%MOD;
    }
    printf("%lld\n", ans%MOD);
    return 0;
}
