#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll N;
// number of nodes at depth d (edges below) inside subtree of p, bounded by N
ll cnt(ll p,ll d){
    if(d<0) return 0;
    ll lo=p, hi=p;
    for(int t=0;t<d;t++){
        if(lo>N) return 0;
        lo*=2; hi=hi*2+1;
        if(lo>N) return 0;
    }
    if(hi>N) hi=N;
    if(lo>hi) return 0;
    return hi-lo+1;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll X,K; scanf("%lld %lld %lld",&N,&X,&K);
        ll ans=cnt(X,K);
        ll cur=X, child=X;
        for(ll up=1; up<=62; up++){
            ll a=cur/2;
            if(a==0) break;
            ll rem=K-up;
            if(rem>=0){
                ans+=cnt(a,rem)-cnt(child,rem-1);
            }
            child=a; cur=a;
        }
        printf("%lld\n",ans);
    }
    return 0;
}
