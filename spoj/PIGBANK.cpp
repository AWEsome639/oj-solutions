#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int E,F;scanf("%d %d",&E,&F);int n;scanf("%d",&n);vector<int> cw(n);vector<ll> cv(n);for(int i=0;i<n;i++)scanf("%lld %d",&cv[i],&cw[i]);int W=F-E;const ll INF=(1LL<<60);vector<ll> dp(W+1,INF);dp[0]=0;for(int w=1;w<=W;w++){ll best=INF;for(int i=0;i<n;i++){if(cw[i]<=w&&dp[w-cw[i]]+cv[i]<best)best=dp[w-cw[i]]+cv[i];}dp[w]=best;}if(dp[W]>=INF)printf("This is impossible.\n");else printf("The minimum amount of money in the piggy-bank is %lld.\n",dp[W]);}return 0;}
