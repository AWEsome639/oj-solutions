#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;
 while(T--){int N,C;scanf("%d %d",&N,&C);vector<string> s(N);for(int i=0;i<N;i++)cin>>s[i];
  vector<int> low(N,-1);for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(s[i][j]=='#')low[j]=i;
  vector<vector<unsigned char>> dp(N,vector<unsigned char>(N,0));
  for(int i=0;i<N;i++)dp[i][C-1]=1;
  for(int i=N-2;i>=0;i--){
   for(int j=0;j<N;j++){
    if(dp[i][j])continue;
    bool ok=dp[i+1][j]>0;
    if(j>0&&dp[i+1][j-1])ok=true;
    if(j+1<N&&dp[i+1][j+1])ok=true;
    if(!ok)continue;
    if(s[i][j]=='.')dp[i][j]=1;
    else if(low[j]==i){for(int k=0;k<=i;k++)dp[k][j]=1;}
   }
  }
  for(int j=0;j<N;j++)putchar(dp[0][j]?'1':'0');putchar('\n');
 }
 return 0;}
