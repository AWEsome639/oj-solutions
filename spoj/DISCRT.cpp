#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mulmod(ll a, ll b, ll m){ return (ll)((__int128)a*b%m); }
static ll pw(ll a, ll e, ll m){ ll r=1%m; a%=m; while(e>0){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static ll exgcd(ll a, ll b, ll &x, ll &y){
    if(b==0){ x=1; y=0; return a; }
    ll g=exgcd(b,a%b,y,x); y-=a/b*x; return g;
}
static ll inv(ll a, ll m){ ll x,y; ll g=exgcd(a%m,m,x,y); if(g!=1) return -1; x%=m; if(x<0)x+=m; return x; }
int main(){
    ll n,k,a;
    while(scanf("%lld %lld %lld",&n,&k,&a)==3){
        // factor n = p^e
        ll p=-1,e=0;
        for(ll i=2;i*i<=n;i++){ if(n%i==0){ p=i; while(n%i==0){ n/=i; e++; } break; } }
        if(p<0){ p=n; e=1; }
        ll N=p; for(ll i=1;i<e;i++) N*=p;        // p^e
        ll phi=(N/p)*(p-1);
        if(k==0){
            if(a%N!=1){ printf("0\n"); continue; }
            // all x coprime: enumerate (valid only when phi is small; guaranteed m<=1e4)
            vector<ll> res;
            for(ll x=1;x<N;x++){ if(std::__gcd(x,N)==1) res.push_back(x); }
            printf("%lld\n",(ll)res.size());
            for(size_t i=0;i<res.size();i++) printf("%lld\n",res[i]);
            continue;
        }
        // factor phi -> distinct primes
        vector<ll> qs;
        { ll t=phi; for(ll i=2;i*i<=t;i++){ if(t%i==0){ qs.push_back(i); while(t%i==0)t/=i; } } if(t>1) qs.push_back(t); }
        // primitive root modulo N
        ll g=-1;
        for(ll cand=2;cand<N;cand++){
            if(cand%p==0) continue;
            bool ok=true;
            for(size_t i=0;i<qs.size();i++){ if(pw(cand,phi/qs[i],N)==1){ ok=false; break; } }
            if(ok){ g=cand; break; }
        }
        if(g<0){ printf("0\n"); continue; }
        // discrete log of a base g modN, modulus phi : BSGS
        ll m=(ll)ceil(sqrt((double)phi)); if(m<1)m=1;
        unordered_map<ll,ll> baby; baby.reserve(m*2+10);
        ll cur=1%N;
        for(ll j=0;j<m;j++){ if(!baby.count(cur)) baby[cur]=j; cur=mulmod(cur,g,N); }
        ll gm=pw(g,m,N); ll igm=inv(gm%N,N);
        ll L=-1, acc=a%N;
        for(ll i=0;i<=m+1 && L<0;i++){
            auto it=baby.find(acc);
            if(it!=baby.end()){ ll y=i*m+it->second; if(y<phi){ L=y; break; } }
            acc=mulmod(acc,igm,N);
        }
        if(L<0){ printf("0\n"); continue; }
        ll d=std::__gcd(k,phi);
        if(L%d!=0){ printf("0\n"); continue; }
        ll kd=k/d, phid=phi/d, Ld=L/d;
        ll iv=inv(kd%phid,phid);
        ll y0=mulmod(Ld%phid,iv,phid);
        ll step=pw(g,phid,N), cx=pw(g,y0,N);
        vector<ll> res; res.reserve((size_t)d);
        for(ll t=0;t<d;t++){ res.push_back(cx); cx=mulmod(cx,step,N); }
        sort(res.begin(),res.end());
        printf("%lld\n",(ll)res.size());
        for(size_t i=0;i<res.size();i++) printf("%lld\n",res[i]);
    }
    return 0;
}
