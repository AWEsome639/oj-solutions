#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int h,w;if(scanf("%d %d",&h,&w)!=2)return 0;
std::vector<std::vector<int>> dp(h+1,std::vector<int>(w+1,0));
std::vector<char> row(w+2);
int ans=0;
for(int i=1;i<=h;i++){ if(scanf("%s",row.data())!=1) break;
 for(int j=1;j<=w;j++){ if(row[j-1]=='#') continue;
  if(i==1&&j==1) dp[i][j]=1;
  else { int best=-1; if(dp[i-1][j]>0) best=std::max(best,dp[i-1][j]); if(dp[i][j-1]>0) best=std::max(best,dp[i][j-1]); dp[i][j]= best<0? -1 : best+1; }
  ans=std::max(ans,dp[i][j]); } }
printf("%d\n",ans);return 0;}
