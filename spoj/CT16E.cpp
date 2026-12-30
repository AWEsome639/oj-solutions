#include <cstdio>
using namespace std;
double a[19][19];
double dp[1<<18];
int main(){
  int n; if(scanf("%d",&n)!=1) return 0;
  for(int i=0;i<n;i++) for(int j=0;j<n;j++) scanf("%lf",&a[i][j]);
  int full = (1<<n)-1;
  dp[full]=1.0;
  for(int mask=full;mask>=1;mask--){
    int k=__builtin_popcount(mask);
    if(k<2) continue;
    double p=dp[mask];
    if(p==0.0) continue;
    double ways = (double)k*(k-1)/2.0;
    double pr = p/ways;
    int ids[18], c=0;
    for(int b=0;b<n;b++) if(mask>>b&1) ids[c++]=b;
    for(int x=0;x<c;x++) for(int y=x+1;y<c;y++){
      int i=ids[x], j=ids[y];
      dp[mask^(1<<j)] += pr*a[i][j];
      dp[mask^(1<<i)] += pr*a[j][i];
    }
  }
  for(int i=0;i<n;i++) printf("%.6f%c", dp[1<<i], i==n-1?'\n':' ');
  return 0;
}
