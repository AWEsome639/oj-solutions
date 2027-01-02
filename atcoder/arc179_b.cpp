#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
int main(){
    int M,N; if(scanf("%d %d",&M,&N)!=2) return 0;
    vector<int> X(M);
    for(int i=0;i<M;i++){ scanf("%d",&X[i]); X[i]--; }
    int full=1<<M;
    vector<int> clearMask(M,0);
    for(int v=0;v<M;v++) for(int b=0;b<M;b++) if(X[b]==v) clearMask[v]|=1<<b;
    vector<ll> dp(full,0), ndp(full,0);
    dp[0]=1;
    for(int step=0;step<N;step++){
        fill(ndp.begin(),ndp.end(),0);
        for(int mask=0;mask<full;mask++){
            ll cur=dp[mask]; if(!cur) continue;
            for(int v=0;v<M;v++){
                if(mask>>v&1) continue;
                int nm = ((mask | (1<<v)) & ~clearMask[v]);
                ndp[nm] += cur; if(ndp[nm]>=MOD) ndp[nm]-=MOD;
            }
        }
        dp.swap(ndp);
    }
    ll ans=0;
    for(int mask=0;mask<full;mask++){ ans+=dp[mask]; if(ans>=MOD) ans-=MOD; }
    printf("%lld\n",ans%MOD);
    return 0;
}
