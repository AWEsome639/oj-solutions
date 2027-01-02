#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n; ll M;
ll A[505];
ll pw(ll x,ll e){
    ll r=1%M; x%=M;
    while(e>0){ if(e&1) r=(__int128)r*x%M; x=(__int128)x*x%M; e>>=1; }
    return r;
}
ll w(int i,int j){
    return (pw(A[i],A[j])+pw(A[j],A[i]))%M;
}
int main(){
    scanf("%d %lld",&n,&M);
    for(int i=0;i<n;i++) scanf("%lld",&A[i]);
    vector<char> in(n,0);
    vector<ll> best(n,0);
    in[0]=1;
    for(int i=1;i<n;i++) best[i]=w(0,i);
    ll ans=0;
    for(int step=1;step<n;step++){
        int k=-1;
        for(int i=0;i<n;i++) if(!in[i] && (k<0 || best[i]>best[k])) k=i;
        in[k]=1; ans+=best[k];
        for(int i=0;i<n;i++) if(!in[i]){
            ll c=w(k,i);
            if(c>best[i]) best[i]=c;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
