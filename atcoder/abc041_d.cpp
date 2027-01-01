#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<int> pre(N,0);
    for(int i=0;i<M;i++){ int x,y; scanf("%d %d",&x,&y); pre[y-1] |= 1<<(x-1); }
    int full=1<<N;
    vector<long long> dp(full,0);
    dp[0]=1;
    for(int mask=0;mask<full;mask++){
        if(!dp[mask]) continue;
        for(int v=0;v<N;v++){
            if(mask>>v&1) continue;
            if((pre[v] & ~mask)!=0) continue;
            dp[mask|(1<<v)] += dp[mask];
        }
    }
    printf("%lld\n", dp[full-1]);
    return 0;
}
