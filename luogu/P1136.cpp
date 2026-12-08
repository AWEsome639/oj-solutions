#include <cstdio>
#include <cstring>
#include <algorithm>
static char s[1005];static int dp[2][105][105][2];
int main(){int n,K;if(scanf("%d %d",&n,&K)!=2)return 0;if(scanf("%s",s)!=1)return 0;
const int NEG=-1e9;memset(dp,0xc0,sizeof(dp));
// dp[cur][a][b][c]: a = 把 j 改成 z 的次数(即该位放 z 而原为 j), b = 把 z 改成 j 的次数, c = 上一位是 j(0)/z(1)
dp[0][0][0][0]=0;dp[0][0][0][1]=NEG;
// before any char, treat as if last was 'j' with 0 count? use c=1 (z) so first char can't form jz
int cur=0;
for(int i=0;i<n;i++){
 int nxt=cur^1;for(int a=0;a<=K;a++)for(int b=0;b<=K;b++){dp[nxt][a][b][0]=dp[nxt][a][b][1]=NEG;}
 for(int a=0;a<=K;a++)for(int b=0;b<=K;b++)for(int c=0;c<2;c++){
  int val=dp[cur][a][b][c];if(val<0&&val!=0)continue;if(val==NEG)continue;
  bool isJ=(s[i]=='j');
  // put 'j' here
  {int na=a+(isJ?0:1);if(na<=K){int add=(c==1)?1:0;if(val+add>dp[nxt][na][b][0])dp[nxt][na][b][0]=val+add;}}
  // put 'z' here
  {int nb=b+(isJ?1:0);if(nb<=K){int add=0;if(val+add>dp[nxt][a][nb][1])dp[nxt][a][nb][1]=val+add;}}}
 cur=nxt;}
int best=0;for(int t=0;t<=K;t++){best=std::max(best,dp[cur][t][t][0]);best=std::max(best,dp[cur][t][t][1]);}
printf("%d\n",best);return 0;}
