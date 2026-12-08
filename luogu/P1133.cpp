#include <cstdio>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;static int v[100005][3];
for(int i=0;i<n;i++)scanf("%d %d %d",&v[i][0],&v[i][1],&v[i][2]);
const long long NEG=-1e18;long long best=NEG;
static long long dp[100005][3][2];
// state: 0 = 当前位置比前一位低(下坡), 1 = 比前一位高(上坡)
for(int f=0;f<3;f++)for(int fs=0;fs<2;fs++){
 for(int j=0;j<3;j++)for(int s=0;s<2;s++)dp[0][j][s]=NEG;
 dp[0][f][fs]=v[0][f];
 for(int i=1;i<n;i++){
  for(int j=0;j<3;j++){
   long long up=NEG,down=NEG;
   for(int pj=0;pj<j;pj++)up=std::max(up,std::max(dp[i-1][pj][0],dp[i-1][pj][1]));
   for(int pj=j+1;pj<3;pj++)down=std::max(down,std::max(dp[i-1][pj][0],dp[i-1][pj][1]));
   dp[i][j][1]=(up>NEG/2)?up+v[i][j]:NEG;
   dp[i][j][0]=(down>NEG/2)?down+v[i][j]:NEG;}}
 for(int j=0;j<3;j++){
  if(j==f)continue;
  if(j>f&&fs==0){ if(dp[n-1][j][1]>NEG/2) best=std::max(best,dp[n-1][j][1]); }
  if(j<f&&fs==1){ if(dp[n-1][j][0]>NEG/2) best=std::max(best,dp[n-1][j][0]); }}}
printf("%lld\n",best);return 0;}
