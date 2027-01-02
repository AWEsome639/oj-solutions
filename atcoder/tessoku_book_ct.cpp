#include <bits/stdc++.h>
using namespace std;
static int dp[1005][1005];
int main(){int N;if(scanf("%d",&N)!=1)return 0;string S;cin>>S;
for(int i=0;i<N;i++)dp[i][i]=1;
for(int len=2;len<=N;len++)for(int i=0;i+len-1<N;i++){int j=i+len-1;
if(S[i]==S[j])dp[i][j]=(len==2?2:dp[i+1][j-1]+2);else dp[i][j]=max(dp[i+1][j],dp[i][j-1]);}
printf("%d\n",dp[0][N-1]);return 0;}
