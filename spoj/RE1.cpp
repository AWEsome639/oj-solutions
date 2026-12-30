#include <cstdio>
#include <cstring>
using namespace std;
const int MOD=1000000007;
static int dp[101][10001];
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  dp[1][0]=1;
  for(int n=2;n<=100;n++){
    long long s=0;
    for(int k=0;k<=10000;k++){
      s += dp[n-1][k];
      if(k-n>=0) s -= dp[n-1][k-n];
      s %= MOD; if(s<0) s+=MOD;
      dp[n][k]=(int)s;
    }
  }
  for(int tc=1;tc<=T;tc++){
    int n,k; scanf("%d %d",&n,&k);
    printf("Case %d: %d\n", tc, dp[n][k]);
  }
  return 0;
}
