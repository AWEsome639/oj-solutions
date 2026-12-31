#include <bits/stdc++.h>
using namespace std;
int main(){int n;long long W;scanf("%d %lld",&n,&W);vector<long long>w(n),v(n);
 for(int i=0;i<n;i++)scanf("%lld %lld",&w[i],&v[i]);
 long long base=w[0];int maxk=3*n+1;
 vector<vector<vector<long long>>>dp(n+1,vector<vector<long long>>(n+1,vector<long long>(maxk,-1)));
 dp[0][0][0]=0;long long ans=0;
 for(int i=0;i<n;i++){long long off=w[i]-base;if(off<0)off=0;
  for(int c=0;c<=i;c++)for(int k=0;k<maxk;k++){if(dp[i][c][k]<0)continue;
   dp[i+1][c][k]=max(dp[i+1][c][k],dp[i][c][k]);
   long long nk=k+off, nc=c+1;
   if(nk<maxk&&base*nc+nk<=W){dp[i+1][nc][nk]=max(dp[i+1][nc][nk],dp[i][c][k]+v[i]);}
  }}
 for(int c=0;c<=n;c++)for(int k=0;k<maxk;k++)ans=max(ans,dp[n][c][k]);
 printf("%lld\n",ans);return 0;}
