#include <cstdio>
#include <algorithm>
using namespace std;
int dp[105][105];char g[105][105];
int main(){int H,W;scanf("%d %d",&H,&W);for(int i=0;i<H;i++)scanf("%s",g[i]);
 const int INF=1000000;
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)dp[i][j]=INF;
 dp[0][0]=(g[0][0]=='#');
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){
  if(i==0&&j==0)continue;int b=(g[i][j]=='#');
  if(i>0)dp[i][j]=min(dp[i][j],dp[i-1][j]+(b&&g[i-1][j]=='.'));
  if(j>0)dp[i][j]=min(dp[i][j],dp[i][j-1]+(b&&g[i][j-1]=='.'));
 }
 printf("%d\n",dp[H-1][W-1]);return 0;}
