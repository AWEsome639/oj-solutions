#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,T,K;scanf("%d %d %d",&n,&T,&K);vector<int> d(n+1);
for(int i=1;i<=n;i++)scanf("%d",&d[i]);
const int INF=1e9;
vector<vector<vector<int>>> dp(n+1, vector<vector<int>>(101, vector<int>(K+1,INF)));
if(K>=0)dp[1][d[1]][1]=0; // replaced, set to d[1] value as one option; but replaced means free
// actually for i=1: if replaced, we may pick any h with used=1; if not replaced, h=d[1] used=0
for(int h=0;h<=100;h++){
dp[1][h][1]=0;
}
dp[1][d[1]][0]=0;
for(int i=2;i<=n;i++){
// replaced
for(int u=0;u<=K;u++){ if(u==0) continue;
for(int h=0;h<=100;h++){
int bestc=INF;
for(int ph=0;ph<=100;ph++)if(dp[i-1][ph][u-1]<INF){
int c=dp[i-1][ph][u-1]+(abs(ph-h)>T?1:0);
if(c<bestc)bestc=c;}
dp[i][h][u]=bestc;}
}
// not replaced
for(int u=0;u<=K;u++){
int h=d[i];int bestc=INF;
for(int ph=0;ph<=100;ph++)if(dp[i-1][ph][u]<INF){
int c=dp[i-1][ph][u]+(abs(ph-h)>T?1:0);
if(c<bestc)bestc=c;}
if(bestc<dp[i][h][u])dp[i][h][u]=bestc;}
}
int ans=INF;for(int u=0;u<=K;u++)for(int h=0;h<=100;h++)ans=min(ans,dp[n][h][u]);
printf("%d\n",ans);return 0;}
