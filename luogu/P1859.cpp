#include <cstdio>
#include <cstring>
#include <algorithm>
static char g[128][128];static int dp[128][128][4],nd[128][128][4];
int main(){int M,N,X0,Y0;if(scanf("%d %d %d %d",&M,&N,&X0,&Y0)!=4)return 0;
for(int i=1;i<=M;i++){static char row[128];scanf("%s",row);for(int j=1;j<=M;j++)g[i][j]=row[j-1];}
int dx[4]={-1,0,1,0},dy[4]={0,1,0,-1}; // 0 up,1 right,2 down,3 left
const int NEG=-1000000;for(int i=0;i<=M;i++)for(int j=0;j<=M;j++)for(int d=0;d<4;d++)dp[i][j][d]=NEG;
dp[X0][Y0][0]=0;
for(int step=0;step<N;step++){static char cmd[32];if(scanf("%s",cmd)!=1)break;
 for(int i=0;i<=M;i++)for(int j=0;j<=M;j++)for(int d=0;d<4;d++)nd[i][j][d]=NEG;
 for(int i=1;i<=M;i++)for(int j=1;j<=M;j++)for(int d=0;d<4;d++){int cur=dp[i][j][d];if(cur==NEG)continue;
  // option: reject -> same state, no +1
  if(cur>nd[i][j][d])nd[i][j][d]=cur;
  if(cmd[0]=='F'||cmd[0]=='B'){int dir=(cmd[0]=='F')?d:(d+2)%4;int ni=i+dx[dir],nj=j+dy[dir];
   if(ni>=1&&ni<=M&&nj>=1&&nj<=M&&g[ni][nj]=='.'){if(cur+1>nd[ni][nj][d])nd[ni][nj][d]=cur+1;}}
  else if(cmd[0]=='L'){int ndd=(d+3)%4;if(cur+1>nd[i][j][ndd])nd[i][j][ndd]=cur+1;}
  else{int ndd=(d+1)%4;if(cur+1>nd[i][j][ndd])nd[i][j][ndd]=cur+1;}}
 memcpy(dp,nd,sizeof(dp));}
int best=NEG;for(int i=1;i<=M;i++)for(int j=1;j<=M;j++)for(int d=0;d<4;d++)if(dp[i][j][d]>best)best=dp[i][j][d];
printf("%d\n",N-best);return 0;}
