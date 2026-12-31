#include <bits/stdc++.h>
using namespace std;
int N,M,A[1005],B[1005];
int dp[1005][1005];
int main(){
    scanf("%d %d",&N,&M);
    for(int i=1;i<=N;i++) scanf("%d",&A[i]);
    for(int i=1;i<=M;i++) scanf("%d",&B[i]);
    for(int i=0;i<=N;i++) for(int j=0;j<=M;j++) dp[i][j]=1000000;
    dp[0][0]=0;
    for(int i=0;i<=N;i++) for(int j=0;j<=M;j++){
        if(i<N) dp[i+1][j]=min(dp[i+1][j], dp[i][j]+1);
        if(j<M) dp[i][j+1]=min(dp[i][j+1], dp[i][j]+1);
        if(i<N&&j<M) dp[i+1][j+1]=min(dp[i+1][j+1], dp[i][j]+(A[i+1]!=B[j+1]?1:0));
    }
    printf("%d\n",dp[N][M]);
    return 0;
}
