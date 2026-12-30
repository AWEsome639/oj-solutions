#include <cstdio>
#include <algorithm>
using namespace std;
int A[15][15], B[15][15]; long long CC[15][15], W[15][15];
long long dp[1<<15];
int main(){
  int t; if(scanf("%d",&t)!=1) return 0;
  while(t--){
    int m; scanf("%d",&m);
    for(int i=0;i<m;i++) for(int j=0;j<m;j++) scanf("%d",&A[i][j]);
    for(int i=0;i<m;i++) for(int j=0;j<m;j++) scanf("%d",&B[i][j]);
    for(int i=0;i<m;i++) for(int j=0;j<m;j++) scanf("%lld",&CC[i][j]);
    for(int i=0;i<m;i++) for(int j=0;j<m;j++) W[i][j]=(long long)min(A[i][j],B[i][j])*CC[i][j];
    int full=1<<m;
    for(int mask=0;mask<full;mask++) dp[mask]=-1;
    dp[0]=0;
    for(int mask=0;mask<full;mask++){
      if(dp[mask]<0) continue;
      int i=__builtin_popcount(mask);
      if(i>=m) continue;
      for(int j=0;j<m;j++){
        if(mask>>j&1) continue;
        long long cand=dp[mask]+W[i][j];
        int nm=mask|1<<j;
        if(cand>dp[nm]) dp[nm]=cand;
      }
    }
    printf("%lld\n", dp[full-1]);
  }
  return 0;
}
