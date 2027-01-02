#include <bits/stdc++.h>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<std::pair<int,int>> td(N);
for(int i=0;i<N;i++)scanf("%d %d",&td[i].first,&td[i].second);
std::sort(td.begin(),td.end(),[](const std::pair<int,int>&a,const std::pair<int,int>&b){return a.second<b.second;});
const int MAXT=1450;std::vector<int> dp(MAXT+1,-1);dp[0]=0;
for(auto&p:td){int t=p.first,d=p.second;
 for(int u=d-t;u>=0;u--)if(dp[u]>=0&&dp[u+t]<dp[u]+1)dp[u+t]=dp[u]+1;}
int best=0;for(int u=0;u<=MAXT;u++)best=std::max(best,dp[u]);
printf("%d\n",best);return 0;}
