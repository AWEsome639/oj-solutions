#include <bits/stdc++.h>
using namespace std;
long long dp[105][5][2];
int main(){string N;int K;cin>>N>>K;int L=N.size();dp[0][0][1]=1;for(int i=0;i<L;i++){int lim=N[i]-'0';for(int u=0;u<=K;u++)for(int t=0;t<2;t++){if(!dp[i][u][t])continue;for(int d=0;d<10;d++){if(t&&d>lim)break;int nu=u+(d!=0);if(nu>K)continue;int nt=(t&&d==lim)?1:0;dp[i+1][nu][nt]+=dp[i][u][t];}}}long long ans=dp[L][K][0]+dp[L][K][1];if(K==0)ans--;printf("%lld\n",ans);}
