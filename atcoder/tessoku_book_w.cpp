
#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int> am(M);
for(int i=0;i<M;i++){int m=0;for(int j=0;j<N;j++){int x;scanf("%d",&x);if(x)m|=1<<j;}am[i]=m;}
int full=(1<<N)-1;vector<int> dp(1<<N,1000);dp[0]=0;
for(int s=0;s<=full;s++){if(dp[s]>=1000)continue;for(int i=0;i<M;i++){int t=s|am[i];if(dp[t]>dp[s]+1)dp[t]=dp[s]+1;}}
int r=dp[full];if(r>=1000)r=-1;printf("%d\n",r);return 0;}
