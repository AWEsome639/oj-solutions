#include <bits/stdc++.h>
using namespace std;
int main(){
    int W; if(scanf("%d",&W)!=1) return 0;
    int N,K; scanf("%d %d",&N,&K);
    vector<int> A(N),B(N);
    for(int i=0;i<N;i++) scanf("%d %d",&A[i],&B[i]);
    vector<vector<int>> dp(K+1, vector<int>(W+1, -1));
    dp[0][0]=0;
    for(int i=0;i<N;i++) for(int k=K-1;k>=0;k--) for(int w=W-A[i];w>=0;w--){
        if(dp[k][w]>=0) dp[k+1][w+A[i]]=max(dp[k+1][w+A[i]], dp[k][w]+B[i]);
    }
    int ans=0;
    for(int k=0;k<=K;k++) for(int w=0;w<=W;w++) ans=max(ans, dp[k][w]);
    printf("%d\n",ans);
    return 0;
}
