#include <cstdio>
#include <algorithm>
const int INF = 1000000;
int a[105][105], d[105][105];
int main(){
  int N; long long K;
  if(scanf("%d %lld",&N,&K)!=2) return 0;
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%d",&a[i][j]);
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) d[i][j] = (i==j)?0 : (a[i][j]?1:INF);
  for(int k=0;k<N;k++) for(int i=0;i<N;i++){ if(d[i][k]>=INF) continue; for(int j=0;j<N;j++){ if(d[k][j]>=INF) continue; int v=d[i][k]+d[k][j]; if(v<d[i][j]) d[i][j]=v; } }
  int Q; if(scanf("%d",&Q)!=1) return 0;
  while(Q--){
    long long s,t; scanf("%lld %lld",&s,&t);
    int s0=(int)((s-1)%N), t0=(int)((t-1)%N);
    int ans=-1;
    if(s0!=t0){ if(d[s0][t0]<INF) ans=d[s0][t0]; }
    else { int best=INF; for(int j=0;j<N;j++){ if(a[s0][j]){ int v=1+d[j][s0]; if(v<best) best=v; } } if(best<INF) ans=best; }
    printf("%d\n", ans);
  }
  return 0;
}
