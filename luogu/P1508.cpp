// P1508 Likecloud-吃、吃、吃
// 按样例校准的模型：起点在「第一行中间」，每次走 正下/左下/右下，一直吃到矩阵最后一行（另一侧）
// dp[i][j] = a[i][j] + max(dp[i-1][j-1], dp[i-1][j], dp[i-1][j+1])
#include <bits/stdc++.h>
using namespace std;
int main(){ int m,n; if(scanf("%d %d",&m,&n)!=2) return 0;
  vector<vector<long long>> a(m, vector<long long>(n));
  for(int i=0;i<m;i++) for(int j=0;j<n;j++) scanf("%lld",&a[i][j]);
  const long long NEG=-(1LL<<60);
  vector<vector<long long>> dp(m, vector<long long>(n, NEG));
  dp[0][n/2]=a[0][n/2];               // 第一行中间出发
  for(int i=1;i<m;i++)
    for(int j=0;j<n;j++){
      long long best=NEG;
      for(int dj=-1;dj<=1;dj++){
        int pj=j+dj; if(pj<0||pj>=n) continue;
        best=max(best, dp[i-1][pj]);
      }
      if(best>NEG/2) dp[i][j]=best+a[i][j];
    }
  long long ans=NEG;
  for(int j=0;j<n;j++) ans=max(ans, dp[m-1][j]);
  printf("%lld\n", ans);
  return 0; }
