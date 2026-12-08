#include <cstdio>
typedef long long ll;
static int n;static ll d[64];static ll dp[64][64];static int root[64][64];
static void pre(int l,int r){if(l>r)return;int k=root[l][r];printf("%d ",k);pre(l,k-1);pre(k+1,r);}
int main(){if(scanf("%d",&n)!=1)return 0;for(int i=1;i<=n;i++)scanf("%lld",&d[i]);
for(int i=1;i<=n;i++){dp[i][i]=d[i];root[i][i]=i;}
for(int len=2;len<=n;len++)for(int i=1;i+len-1<=n;i++){int j=i+len-1;ll best=-1;int bk=-1;
 for(int k=i;k<=j;k++){ll L=(k==i)?1:dp[i][k-1];ll R=(k==j)?1:dp[k+1][j];ll v=L*R+d[k];
  if(v>best){best=v;bk=k;}}
 dp[i][j]=best;root[i][j]=bk;}
printf("%lld\n",dp[1][n]);pre(1,n);printf("\n");return 0;}
