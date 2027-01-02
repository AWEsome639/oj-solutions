#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long W;if(scanf("%d %lld",&N,&W)!=2)return 0;vector<long long>w(N),v(N);int V=0;
for(int i=0;i<N;i++){scanf("%lld %lld",&w[i],&v[i]);V+=(int)v[i];}
const long long INF=(long long)4e18;
vector<long long>dp(V+1,INF);dp[0]=0;
for(int i=0;i<N;i++)for(int j=V;j>=(int)v[i];j--){if(dp[j-v[i]]+w[i]<=W&&dp[j-v[i]]+w[i]<dp[j])dp[j]=dp[j-v[i]]+w[i];}
int ans=0;for(int j=0;j<=V;j++)if(dp[j]<=W)ans=j;
printf("%d\n",ans);return 0;}
