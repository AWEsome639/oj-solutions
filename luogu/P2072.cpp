#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
int main(){int N,M,K;if(scanf("%d %d %d",&N,&M,&K)!=3)return 0;static int a[1005];for(int i=0;i<N;i++)scanf("%d",&a[i]);
// greedy for min groups
int groups=0,i=0;while(i<N){groups++;static int used[1005];static int stamp[1005];memset(used,0,sizeof(used));int dist=0;
 while(i<N&&dist+(used[a[i]]==0?1:0)<=K){if(!used[a[i]]){used[a[i]]=1;dist++;}i++;}}
// DP for min total distinct
static int dp[1005];for(int t=0;t<=N;t++)dp[t]=1e9;dp[0]=0;
for(int en=1;en<=N;en++){static int cnt[1005];memset(cnt,0,sizeof(cnt));int dist=0;
 for(int st=en-1;st>=0;st--){if(cnt[a[st]]==0)dist++;cnt[a[st]]++;if(dist>K)break;
  if(dp[st]+dist<dp[en])dp[en]=dp[st]+dist;}}
printf("%d\n%d\n",groups,dp[N]);return 0;}
