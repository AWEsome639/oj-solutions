#include <bits/stdc++.h>
using namespace std;
static int pairAB[307][307];
static int cnt[307][307];
int main(){
  int N,M,K; if(scanf("%d %d %d",&N,&M,&K)!=3) return 0;
  for(int i=0;i<M;i++){ int a,b; scanf("%d %d",&a,&b); pairAB[a][b]++; }
  for(int l=N;l>=1;l--) for(int r=1;r<=N;r++){
    int v=pairAB[l][r];
    if(l+1<=N) v+=cnt[l+1][r];
    if(r-1>=1) v+=cnt[l][r-1];
    if(l+1<=N&&r-1>=1) v-=cnt[l+1][r-1];
    cnt[l][r]=v;
  }
  const int NEG=-1000000;
  vector<vector<int>> dp(K+1, vector<int>(N+1, NEG));
  dp[0][0]=0;
  for(int k=1;k<=K;k++){
    for(int i=k;i<=N;i++){
      int best=NEG;
      for(int p=k-1;p<i;p++){
        if(dp[k-1][p]==NEG) continue;
        int v=dp[k-1][p]+cnt[p+1][i];
        if(v>best) best=v;
      }
      dp[k][i]=best;
    }
  }
  printf("%d\n",dp[K][N]);
  return 0;
}
