#include <bits/stdc++.h>
using namespace std;
int main(){int N,M; long long K; if(scanf("%d %d %lld",&N,&M,&K)!=3)return 0;
 vector<long long> H(N+1); for(int i=1;i<=N;i++) scanf("%lld",&H[i]);
 vector<long long> R(N+1,0);
 for(int j=0;j<M;j++){int p; long long r; scanf("%d %lld",&p,&r); R[p]+=r;}
 const long long NEG=LLONG_MIN/4;
 vector<long long> dp(N+1,NEG);
 long long v1=K-H[1];
 if(v1<0){ puts("-1"); return 0; }
 dp[1]=v1+R[1];
 for(int j=2;j<=N;j++){
  for(int i=j-2;i<=j-1;i++){ if(i<1) continue; if(dp[i]==NEG) continue;
   long long v=dp[i]-H[j];
   if(v<0) continue;
   v+=R[j];
   if(v>dp[j]) dp[j]=v;
  }
 }
 if(dp[N]==NEG) puts("-1"); else printf("%lld\n",dp[N]);
 return 0;}
