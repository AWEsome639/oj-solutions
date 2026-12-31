#include <bits/stdc++.h>
#include <numeric>
using namespace std;
typedef long long ll;
ll egcd(ll a,ll b,ll&x,ll&y){ if(!b){x=1;y=0;return a;} ll g=egcd(b,a%b,y,x); y-=a/b*x; return g; }
int main(){
    int T; scanf("%d",&T);
    while(T--){
        ll N,S,K; scanf("%lld %lld %lld",&N,&S,&K);
        ll g=std::gcd(K,N);
        ll target=((N-S)%N+N)%N;
        if(target%g){ puts("-1"); continue; }
        ll m=N/g, kk=(K/g)%m, t=(target/g)%m;
        ll x,y; egcd(kk,m,x,y);
        x=((x%m)+m)%m;
        ll ans=(__int128)x*t%m;
        if(ans==0) ans=m;
        printf("%lld\n",ans);
    }
    return 0;
}
