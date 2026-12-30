#include <cstdio>
using namespace std;
const int MOD=1000000007;
static int dp[1002][1004];
int main(){
  int MAXN=1000, MAXK=1000;
  for(int k=0;k<=MAXK+1;k++) dp[0][k]=1;
  for(int n=1;n<=MAXN;n++) dp[n][MAXK+1]=0;
  for(int n=1;n<=MAXN;n++){
    for(int k=MAXK;k>=1;k--){
      long long v = dp[n][k+1];
      if(n-k>=0) v += dp[n-k][k];
      dp[n][k]=(int)(v%MOD);
    }
  }
  int t; if(scanf("%d",&t)!=1) return 0;
  while(t--){
    int n,k; scanf("%d %d",&n,&k);
    printf("%d\n", dp[n][k]);
  }
  return 0;
}
