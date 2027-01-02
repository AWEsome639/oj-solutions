
#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>A(N+1),B(N+1);
for(int i=1;i<=N-1;i++)scanf("%d",&A[i]);
for(int i=1;i<=N-1;i++)scanf("%d",&B[i]);
vector<int> dp(N+1,INT_MIN);dp[N]=0;
for(int i=N-1;i>=1;i--){dp[i]=max(dp[A[i]]+100,dp[B[i]]+150);}
printf("%d\n",dp[1]);return 0;}
