#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<long long>A(n+1,0),B(n+1,0),dp(n+1,0);
for(int i=2;i<=n;i++)scanf("%lld",&A[i]);
for(int i=3;i<=n;i++)scanf("%lld",&B[i]);
const long long INF=(1LL<<60);
for(int i=1;i<=n;i++)dp[i]=INF;dp[1]=0;
for(int i=1;i<=n;i++){
 if(i+1<=n)dp[i+1]=min(dp[i+1],dp[i]+A[i+1]);
 if(i+2<=n)dp[i+2]=min(dp[i+2],dp[i]+B[i+2]);}
printf("%lld\n",dp[n]);}
