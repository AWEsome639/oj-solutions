#include <bits/stdc++.h>
using namespace std;
const int MOD=1000000007;
static int rs[2005][2005],cs[2005][2005],dg[2005][2005],dp[2005][2005];
int main(){int H,W;scanf("%d %d",&H,&W);vector<string> g(H);for(int i=0;i<H;i++)cin>>g[i];dp[0][0]=1;for(int i=0;i<H;i++)for(int j=0;j<W;j++){if(g[i][j]=='#'){rs[i][j]=cs[i][j]=dg[i][j]=dp[i][j]=0;continue;}if(i==0&&j==0){rs[0][0]=cs[0][0]=dg[0][0]=1;continue;}long long v=0;if(j>0)v+=rs[i][j-1];if(i>0)v+=cs[i-1][j];if(i>0&&j>0)v+=dg[i-1][j-1];v%=MOD;dp[i][j]=(int)v;int s=(int)v;rs[i][j]=(int)(((j>0?rs[i][j-1]:0LL)+s)%MOD);cs[i][j]=(int)(((i>0?cs[i-1][j]:0LL)+s)%MOD);dg[i][j]=(int)((((i>0&&j>0)?dg[i-1][j-1]:0LL)+s)%MOD);}printf("%d\n",dp[H-1][W-1]);}
