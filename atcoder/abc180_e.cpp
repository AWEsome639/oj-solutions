#include <bits/stdc++.h>
using namespace std;
long long dp[1<<17][17];
int main(){int n;scanf("%d",&n);vector<long long> X(n),Y(n),Z(n);for(int i=0;i<n;i++)scanf("%lld %lld %lld",&X[i],&Y[i],&Z[i]);auto cost=[&](int i,int j){long long d=llabs(X[j]-X[i])+llabs(Y[j]-Y[i]);long long dz=Z[j]-Z[i];if(dz>0)d+=dz;return d;};for(int i=0;i<(1<<n);i++)for(int j=0;j<n;j++)dp[i][j]=LLONG_MAX/4;dp[1][0]=0;for(int mask=1;mask<(1<<n);mask++)for(int v=0;v<n;v++){if(dp[mask][v]>=LLONG_MAX/4)continue;for(int u=0;u<n;u++){if(mask>>u&1)continue;long long nv=dp[mask][v]+cost(v,u);if(nv<dp[mask|(1<<u)][u])dp[mask|(1<<u)][u]=nv;}}long long ans=LLONG_MAX/4;for(int v=0;v<n;v++){if(dp[(1<<n)-1][v]>=LLONG_MAX/4)continue;ans=min(ans,dp[(1<<n)-1][v]+cost(v,0));}printf("%lld\n",ans);}
