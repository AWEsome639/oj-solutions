#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static bool isPrime[50];
static ll countUpTo(ll x){
    if(x<0) return 0;
    int dig[10];
    for(int i=9;i>=0;i--){ dig[i]=(int)(x%10); x/=10; }
    static ll dp[2][91], ndp[2][91];
    memset(dp,0,sizeof(dp));
    dp[1][45]=1;
    for(int i=0;i<10;i++){
        memset(ndp,0,sizeof(ndp));
        for(int tight=0;tight<2;tight++){
            int lim = tight ? dig[i] : 9;
            for(int idx=0;idx<=90;idx++){
                ll ways=dp[tight][idx];
                if(!ways) continue;
                for(int d=0;d<=lim;d++){
                    int ni = idx + ((i%2==0) ? d : -d);
                    int nt = tight && (d==lim);
                    ndp[nt][ni]+=ways;
                }
            }
        }
        memcpy(dp,ndp,sizeof(dp));
    }
    ll ans=0;
    for(int diff=2;diff<=45;diff++) if(isPrime[diff]) ans += dp[0][45+diff]+dp[1][45+diff];
    return ans;
}
int main(){
    for(int i=2;i<=45;i++){
        bool ok=true;
        for(int j=2;j*j<=i;j++) if(i%j==0){ok=false;break;}
        isPrime[i]=ok;
    }
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll a,b; scanf("%lld%lld",&a,&b);
        if(a>b) swap(a,b);
        printf("%lld\n", countUpTo(b)-countUpTo(a-1));
    }
    return 0;
}
