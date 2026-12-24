#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<ll> top(n+2,0), bot(n+2,0);
    ll ans=0;
    for(int i=0;i<2*n;i++){
        ll a,b; scanf("%lld %lld",&a,&b);
        if(a<1){ ans+=1-a; a=1; }
        if(a>n){ ans+=a-n; a=n; }
        if(b<1){ ans+=1-b; b=1; }
        if(b>2){ ans+=b-2; b=2; }
        if(b==1) bot[a]++; else top[a]++;
    }
    int topIdx=1, botIdx=1;
    for(int i=1;i<=n;i++){
        while(topIdx<=i && top[i]>0){ ans+=i-topIdx; topIdx++; top[i]--; }
        while(botIdx<=i && bot[i]>0){ ans+=i-botIdx; botIdx++; bot[i]--; }
        while(botIdx<=i && top[i]>0){ ans+=i-botIdx+1; botIdx++; top[i]--; }
        while(topIdx<=i && bot[i]>0){ ans+=i-topIdx+1; topIdx++; bot[i]--; }
        top[i+1]+=top[i];
        bot[i+1]+=bot[i];
        ans+=top[i]+bot[i];
    }
    printf("%lld\n",ans);
    return 0;
}
