#include <bits/stdc++.h>
using namespace std;
static int dp[1000005];
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    int ans=0;
    for(int i=0;i<N;i++){
        int x; scanf("%d",&x);
        int cand=dp[x-1]+1;
        if(cand>dp[x]) dp[x]=cand;
        if(dp[x]>ans) ans=dp[x];
    }
    printf("%d\n",ans);
    return 0;
}
