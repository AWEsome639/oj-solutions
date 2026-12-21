#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>W(N);vector<ll>H(N),B(N);ll S=0,base=0;for(int i=0;i<N;i++){scanf("%d %lld %lld",&W[i],&H[i],&B[i]);S+=W[i];base+=B[i];}
 int cap=(int)(S/2);const ll NEG=-(1LL<<60);vector<ll>dp(cap+1,NEG);dp[0]=0;
 for(int i=0;i<N;i++){int w=W[i];ll g=H[i]-B[i];if(w>cap)continue;for(int j=cap;j>=w;j--){if(dp[j-w]!=NEG){ll v=dp[j-w]+g;if(v>dp[j])dp[j]=v;}}}
 ll best=NEG;for(int j=0;j<=cap;j++)if(dp[j]>best)best=dp[j];
 printf("%lld\n",base+best);return 0;}
