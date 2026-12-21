#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int H,W;scanf("%d %d",&H,&W);vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 vector<int> orig(H,0);for(int i=0;i<H;i++)for(int j=0;j<W;j++)if(S[i][j]=='#')orig[i]|=1<<j;
 int M=1<<W;const int INF=1e9;vector<int> dp(M,INF),ndp(M,INF);
 for(int m=0;m<M;m++) if((m&~orig[0])==0) dp[m]=__builtin_popcount(orig[0]&~m);
 for(int i=1;i<H;i++){ fill(ndp.begin(),ndp.end(),INF);
   for(int m=0;m<M;m++){ if(m&~orig[i]) continue; int cost=__builtin_popcount(orig[i]&~m);
     for(int pm=0;pm<M;pm++){ if(dp[pm]>=INF) continue; int both=pm&m; if(both&(both<<1)) continue; int v=dp[pm]+cost; if(v<ndp[m])ndp[m]=v; } }
   dp.swap(ndp); }
 int ans=INF;for(int m=0;m<M;m++)ans=min(ans,dp[m]);printf("%d\n",ans);}
 return 0;}
