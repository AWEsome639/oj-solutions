#include <cstdio>
#include <algorithm>
using namespace std;
int v[16], C[16];
long long dp[1<<15][15];
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int n; scanf("%d",&n);
    for(int i=0;i<n;i++) scanf("%d",&v[i]);
    for(int i=0;i<n;i++) scanf("%d",&C[i]);
    if(n<=1){ printf("0\n"); continue; }
    int full=1<<n;
    for(int m=0;m<full;m++) for(int j=0;j<n;j++) dp[m][j]=-1;
    for(int i=0;i<n;i++) dp[1<<i][i]=0;
    for(int m=1;m<full;m++){
      int cnt=__builtin_popcount(m);
      if(cnt>=n) continue;
      int nxt=cnt; // 0-based position of new element -> term uses C[nxt] (i=nxt+1 in 1-based, i>=2 -> nxt>=1)
      for(int last=0;last<n;last++){
        if(dp[m][last]<0) continue;
        if(!(m>>last&1)) continue;
        for(int j=0;j<n;j++){
          if(m>>j&1) continue;
          long long add=(long long)llabs((long long)v[j]-v[last])*C[nxt];
          long long cand=dp[m][last]+add;
          int nm=m|1<<j;
          if(dp[nm][j]<0||cand<dp[nm][j]) dp[nm][j]=cand;
        }
      }
    }
    long long best=-1;
    for(int j=0;j<n;j++) if(dp[full-1][j]>=0&&(best<0||dp[full-1][j]<best)) best=dp[full-1][j];
    printf("%lld\n", best);
  }
  return 0;
}
