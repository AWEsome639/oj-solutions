#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll pw(ll b,ll e,ll m){ll r=1%m;b%=m;while(e>0){if(e&1)r=r*b%m;b=b*b%m;e>>=1;}return r;}
int legendre(ll a,ll p){ll t=pw(a,(p-1)/2,p);return t==1?1:(t==0?0:-1);}
ll modsqrt(ll a,ll p){
    if(a==0) return 0;
    if(p==2) return a;
    if(legendre(a,p)!=1) return -1;
    ll q=p-1,s=0;
    while((q&1)==0){q>>=1;s++;}
    if(s==1) return pw(a,(p+1)/4,p);
    ll z=2;
    while(legendre(z,p)!= -1) z++;
    ll c=pw(z,q,p),x=pw(a,(q+1)/2,p),t=pw(a,q,p),m=s;
    while(t!=1){
        ll i=1,tt=t*t%p;
        while(tt!=1){tt=tt*tt%p;i++;}
        ll b=pw(c,pw(2,m-i-1,p),p);
        x=x*b%p; c=b*b%p; t=t*c%p; m=i;
    }
    return x;
}
int main(){
    ll p;
    if(scanf("%lld",&p)!=1) return 0;
    ll t=1,s=-1;
    for(ll try_t=1;try_t<p;try_t++){
        ll v=(1+try_t*try_t)%p;
        if(v==0) continue;
        ll r=modsqrt(v,p);
        if(r>0){t=try_t;s=r;break;}
    }
    if(s<0){return 0;}
    // order of s
    ll ord=p-1;
    vector<ll> f;
    ll x=p-1;
    for(ll d=2;d*d<=x;d++) if(x%d==0){f.push_back(d);while(x%d==0)x/=d;}
    if(x>1) f.push_back(x);
    for(size_t i=0;i<f.size();i++) while(ord%f[i]==0 && pw(s,ord/f[i],p)==1) ord/=f[i];
    vector<ll> xs,ys;
    ll cur=1%p;
    for(ll i=0;i<ord;i++){ xs.push_back(cur); ys.push_back(t*cur%p); cur=cur*s%p; }
    printf("%lld\n",ord);
    for(ll i=0;i<ord;i++) printf("%lld%c",xs[i],i+1==ord?'\n':' ');
    for(ll i=0;i<ord;i++) printf("%lld%c",ys[i],i+1==ord?'\n':' ');
    return 0;
}
