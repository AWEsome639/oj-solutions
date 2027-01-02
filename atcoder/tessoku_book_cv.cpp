#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  vector<double> X(N),Y(N);
  for(int i=0;i<N;i++) scanf("%lf %lf",&X[i],&Y[i]);
  if(N==1){ printf("0.000000000000\n"); return 0; }
  vector<vector<double>> d(N, vector<double>(N,0.0));
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) d[i][j]=hypot(X[i]-X[j],Y[i]-Y[j]);
  int M=1<<N;
  const double INFV=1e18;
  vector<vector<double>> dp(M, vector<double>(N, INFV));
  dp[1][0]=0.0;
  for(int m=1;m<M;m++){
    for(int i=0;i<N;i++){
      if(!((m>>i)&1)) continue;
      if(dp[m][i]>=INFV/2) continue;
      for(int j=0;j<N;j++){
        if((m>>j)&1) continue;
        double nd=dp[m][i]+d[i][j];
        int nm=m|(1<<j);
        if(nd<dp[nm][j]) dp[nm][j]=nd;
      }
    }
  }
  double ans=INFV;
  for(int i=0;i<N;i++){ double v=dp[M-1][i]+d[i][0]; if(v<ans) ans=v; }
  printf("%.12f\n",ans);
  return 0;
}
