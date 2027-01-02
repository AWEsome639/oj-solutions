#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int main(){
    int N,M,K;
    if(scanf("%d %d %d",&N,&M,&K)!=3) return 0;
    vector<vector<int>> bad(N);
    for(int i=0;i<M;i++){
        int u,v; scanf("%d %d",&u,&v); u--; v--;
        bad[u].push_back(v); bad[v].push_back(u);
    }
    vector<long long> dp(N,0), ndp(N,0);
    dp[0]=1;
    long long S=1;
    for(int day=0; day<K; day++){
        for(int v=0;v<N;v++){
            long long x = S - dp[v];
            for(int u: bad[v]) x -= dp[u];
            x %= MOD;
            if(x<0) x+=MOD;
            ndp[v]=x;
        }
        S=0;
        for(int v=0;v<N;v++){ S += ndp[v]; S%=MOD; }
        dp.swap(ndp);
    }
    printf("%lld\n",dp[0]%MOD);
    return 0;
}
