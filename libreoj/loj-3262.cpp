#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll gcd(ll a,ll b){ while(b){ll t=a%b;a=b;b=t;} return a; }
ll extgcd(ll a,ll b,ll &x,ll &y){
    if(b==0){x=1;y=0;return a;}
    ll x1,y1; ll g=extgcd(b,a%b,x1,y1);
    x=y1; y=x1-(a/b)*y1; return g;
}
ll modinv(ll a,ll m){ ll x,y; extgcd(a,m,x,y); return ((x%m)+m)%m; }
int main(){
    ll n,x; scanf("%lld %lld",&n,&x);
    ll ans=0;
    for(ll u=1;u<=n;u++){
        for(ll v=1;v<=n;v++){
            ll w=n-u*v;
            if(w<=0) break;
            ll g=gcd(u,v);
            if(w%g) continue;
            ll u1=u/g, v1=v/g, w1=w/g;
            ll inv = (u1==1)?0:modinv(v1,u1);
            ll c0=(w1%u1)*inv%u1;
            ll cstart = c0==0? u1:c0;
            ll d0=(w1-v1*cstart)/u1;
            if(d0<1) continue;
            ll cnt=(d0-1)/v1+1;
            ll exclC=0, exclD=0, both=0;
            ll cx=x-u, dx=x-v;
            if(cx>=1){
                if((v1*cx)%u1==w1%u1){
                    ll dd=(w1-v1*cx)/u1;
                    if(dd>=1) exclC=1;
                }
            }
            if(dx>=1){
                if((u1*dx)%v1==w1%v1){
                    ll cc=(w1-u1*dx)/v1;
                    if(cc>=1) exclD=1;
                }
            }
            if(cx>=1 && dx>=1 && v1*cx+u1*dx==w1) both=1;
            ans += cnt - exclC - exclD + both;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
// Time: O(n log n log n), Memory: O(1)
