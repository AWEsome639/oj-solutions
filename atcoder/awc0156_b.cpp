#include <bits/stdc++.h>
using namespace std;
int main(){int N; if(scanf("%d",&N)!=1)return 0;
 vector<long long> A(N+1); for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
 const long long INF=(long long)4e18;
 vector<long long> dp(N+1,INF); dp[1]=0;
 for(int i=1;i<=N;i++){ if(dp[i]==INF) continue;
  if(i+1<=N) dp[i+1]=min(dp[i+1], dp[i]+max(0LL,A[i+1]-A[i]));
  if(i+2<=N) dp[i+2]=min(dp[i+2], dp[i]+max(0LL,A[i+2]-A[i]));
 }
 printf("%lld\n",dp[N]); return 0;}
