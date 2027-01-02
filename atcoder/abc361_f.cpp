#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
ll isqrt(ll n){
    ll r=(ll)sqrt((long double)n);
    while((__int128)(r+1)*(r+1)<=n) r++;
    while((__int128)r*r>n) r--;
    return r;
}
int main(){
    ll N;
    if(scanf("%lld",&N)!=1) return 0;
    set<ll> s;
    ll r=isqrt(N);              // squares 2^2 .. r^2 : (r-1) values
    ll ans=(r>=2)?(r-1):0;
    for(int b=3;b<=60;b++){
        ull p=1; bool big=false;
        for(int t=0;t<b;t++){ p*=2ULL; if(p>(ull)N){ big=true; break; } }
        if(big) break;
        for(ll a=2;;a++){
            ull v=1; bool over=false;
            for(int t=0;t<b;t++){
                v*=(ull)a;
                if(v>(ull)N){ over=true; break; }
            }
            if(over) break;
            s.insert((ll)v);
        }
    }
    for(ll v: s){
        ll q=isqrt(v);
        if(q*q!=v) ans++;
    }
    printf("%lld\n",ans+1);
    return 0;
}
