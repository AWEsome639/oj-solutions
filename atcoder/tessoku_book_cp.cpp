#include <bits/stdc++.h>
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;std::vector<ll> h(N+1);for(int i=1;i<=N;i++)scanf("%lld",&h[i]);
std::vector<ll> dp(N+1,0);std::vector<int> pr(N+1,0);
for(int i=2;i<=N;i++){dp[i]=(ll)4e18;
 ll c1=dp[i-1]+llabs(h[i]-h[i-1]);
 if(c1<dp[i]){dp[i]=c1;pr[i]=i-1;}
 if(i>=3){ll c2=dp[i-2]+llabs(h[i]-h[i-2]);if(c2<dp[i]){dp[i]=c2;pr[i]=i-2;}}}
std::vector<int> path;int v=N;while(v>0){path.push_back(v);if(v==1)break;v=pr[v];}
std::reverse(path.begin(),path.end());
printf("%d\n",(int)path.size());
for(size_t i=0;i<path.size();i++)printf(i?" %d":"%d",path[i]);
printf("\n");return 0;}
