#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static ll eulerPhi(ll n){
    ll res=n, x=n;
    for(ll p=2;p*p<=x;p++){
        if(x%p==0){
            while(x%p==0) x/=p;
            res=res/p*(p-1);
        }
    }
    if(x>1) res=res/x*(x-1);
    return res;
}
static vector<ll> mods;
static ll modpow(ll a, ll e, ll m){
    ll r=1%m; a%=m;
    while(e>0){
        if(e&1) r=(ll)((__int128)r*a%m);
        a=(ll)((__int128)a*a%m);
        e>>=1;
    }
    return r;
}
// min(e↑↑h, cap), e>=2, cap>=1
static ll towerCap(ll e, ll h, ll cap){
    if(cap<=1) return cap;
    if(h==0) return 1;
    if(h==1) return min(e,cap);
    if(e>=cap) return cap;
    ll p=1, need=0;
    while(p<cap){
        p=(ll)((__int128)p*e > cap ? cap : (__int128)p*e);
        need++;
    }
    ll t=towerCap(e,h-1,need);
    if(t>=need) return cap;
    ll v=1;
    for(ll i=0;i<t;i++) v*=e; // v < cap guaranteed
    return v;
}
static ll towerMod(ll e, ll h, int d){
    ll m=mods[d];
    if(m==1) return 0;
    if(h==0) return 1%m;
    if(h==1) return e%m;
    ll ph=mods[d+1];
    ll capped=towerCap(e,h-1,ph);
    ll exp;
    if(capped>=ph){
        exp = towerMod(e,h-1,d+1) + ph;
    } else {
        exp = capped;
    }
    return modpow(e%m, exp, m);
}
int main(){
    mods.push_back(1000000000LL);
    while(mods.back()!=1) mods.push_back(eulerPhi(mods.back()));
    int C;
    if(scanf("%d",&C)!=1) return 0;
    const ll LIM=1000000000LL;
    string out;
    out.reserve((size_t)C*16);
    while(C--){
        ll e,a;
        scanf("%lld %lld",&e,&a);
        if(e==0){
            if(a==0 || (a%2==0)) out += "1\n";
            else out += "0\n";
            continue;
        }
        if(e==1){ out += "1\n"; continue; }
        ll cap=towerCap(e,a,LIM);
        if(cap<LIM){
            out += to_string(cap);
            out += '\n';
        } else {
            ll r=towerMod(e,a,0);
            char buf[20];
            snprintf(buf,sizeof(buf),"...%09lld\n", r);
            out += buf;
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
