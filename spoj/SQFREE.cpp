#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll isqrt(ll x){
    ll r=(ll)sqrt((long double)x);
    while((r+1)*(r+1)<=x) r++;
    while(r*r>x) r--;
    return r;
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    vector<ll> qs(T);
    ll maxn=0;
    for(int i=0;i<T;i++){ scanf("%lld",&qs[i]); maxn=max(maxn,qs[i]); }
    int N=(int)isqrt(maxn);
    vector<int> lp(N+1), primes;
    vector<signed char> mu(N+1);
    mu[1]=1;
    for(int i=2;i<=N;i++){
        if(!lp[i]){ lp[i]=i; primes.push_back(i); mu[i]=-1; }
        for(int p: primes){
            ll v=1LL*p*i;
            if(v>N || p>lp[i]) break;
            lp[v]=p;
            mu[v]=(p==lp[i])?0:(signed char)(-mu[i]);
        }
    }
    vector<int> M(N+1);
    for(int i=1;i<=N;i++) M[i]=M[i-1]+mu[i];
    const int K=100000;
    for(ll n: qs){
        ll R=isqrt(n);
        int lim=(int)min<ll>(R,K);
        ll ans=0;
        for(int i=1;i<=lim;i++) ans += (ll)mu[i]*(n/(1LL*i*i));
        ll i=lim+1;
        while(i<=R){
            ll v=n/(i*i);
            if(v==0) break;
            ll r=isqrt(n/v);
            if(r>R) r=R;
            ans += v*(ll)(M[(int)r]-M[(int)i-1]);
            i=r+1;
        }
        printf("%lld\n",ans);
    }
    return 0;
}
