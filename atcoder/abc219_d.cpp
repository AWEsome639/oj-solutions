#include <cstdio>
#include <vector>
#include <algorithm>
const int INF=1000000;
int main(){int n;if(scanf("%d",&n)!=1)return 0;int X,Y;
if(scanf("%d %d",&X,&Y)!=2)return 0;
std::vector<int> a(n),b(n);
for(int i=0;i<n;i++)scanf("%d %d",&a[i],&b[i]);
std::vector<std::vector<int>> dp(X+1,std::vector<int>(Y+1,INF));
dp[0][0]=0;
for(int i=0;i<n;i++){
  for(int x=X;x>=0;x--)for(int y=Y;y>=0;y--){
    if(dp[x][y]==INF)continue;
    int nx=std::min(X,x+a[i]),ny=std::min(Y,y+b[i]);
    if(dp[nx][ny]>dp[x][y]+1)dp[nx][ny]=dp[x][y]+1;
  }
}
printf("%d\n",dp[X][Y]>=INF?-1:dp[X][Y]);return 0;}
