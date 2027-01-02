#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long dp[8];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 static char s[100005];if(scanf("%s",s)!=1)return 0;
 const char*w="atcoder";dp[0]=1;
 for(int i=0;i<N;i++)for(int j=6;j>=0;j--)if(s[i]==w[j])dp[j+1]=(dp[j+1]+dp[j])%MOD;
 printf("%lld\n",dp[7]);return 0;}
