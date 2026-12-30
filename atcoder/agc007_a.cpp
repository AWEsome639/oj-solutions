#include <cstdio>
#include <cstring>
int main(){int h,w;if(scanf("%d %d",&h,&w)!=2)return 0;char g[10][10];
int cnt=0;for(int i=0;i<h;i++){scanf("%s",g[i]);for(int j=0;j<w;j++)if(g[i][j]=='#')cnt++;}
if(cnt!=h+w-1){printf("Impossible\n");return 0;}
bool dp[10][10];memset(dp,0,sizeof(dp));dp[0][0]=(g[0][0]=='#');
for(int i=0;i<h;i++)for(int j=0;j<w;j++){if(i==0&&j==0)continue;dp[i][j]=false;
 if(g[i][j]!='#')continue;
 if(i>0&&dp[i-1][j])dp[i][j]=true;if(j>0&&dp[i][j-1])dp[i][j]=true;}
printf("%s\n",dp[h-1][w-1]?"Possible":"Impossible");return 0;}
