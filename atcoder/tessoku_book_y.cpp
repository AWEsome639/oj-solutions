
#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string> g(H);for(int i=0;i<H;i++)cin>>g[i];
vector<vector<long long>> dp(H,vector<long long>(W,0));
for(int i=0;i<H;i++)for(int j=0;j<W;j++){if(g[i][j]=='#'){dp[i][j]=0;continue;}
 if(i==0&&j==0){dp[i][j]=1;continue;}
 long long v=0;if(i>0)v+=dp[i-1][j];if(j>0)v+=dp[i][j-1];dp[i][j]=v;}
printf("%lld\n",dp[H-1][W-1]);return 0;}
