#include <bits/stdc++.h>
using namespace std;
static short dp[2001][2001];
int main(){char s[2005],t[2005];scanf("%s",s);scanf("%s",t);
int n=strlen(s),m=strlen(t);
for(int i=0;i<=n;i++)for(int j=0;j<=m;j++){
 if(i==0||j==0){dp[i][j]=0;continue;}
 if(s[i-1]==t[j-1])dp[i][j]=dp[i-1][j-1]+1;
 else dp[i][j]=max(dp[i-1][j],dp[i][j-1]);}
printf("%d\n",(int)dp[n][m]);}
