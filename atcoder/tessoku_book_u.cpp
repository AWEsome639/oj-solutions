
#include <bits/stdc++.h>
using namespace std;
int dp[2005][2005];
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>P(N+1),A(N+1);
for(int i=1;i<=N;i++)scanf("%d %d",&P[i],&A[i]);
for(int len=1;len<=N;len++)for(int l=1;l+len-1<=N;l++){int r=l+len-1;
 if(len==1){dp[l][r]=0;continue;}
 int g1=(P[l]>=l+1&&P[l]<=r)?A[l]:0;
 int g2=(P[r]>=l&&P[r]<=r-1)?A[r]:0;
 dp[l][r]=max(dp[l+1][r]+g1,dp[l][r-1]+g2);}
printf("%d\n",dp[1][N]);return 0;}
