#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,D;cin>>N>>D;const long long INF=1e18;vector<long long> dp(D+1,INF);dp[0]=0;
for(int i=0;i<N;i++){long long C;int F;cin>>C>>F;
 for(int d=0;d<=D;d++){if(dp[d]==INF)continue;int t=d+F;if(t>D)t=D;long long v=dp[d]+C;if(v<dp[t])dp[t]=v;}}
cout<<dp[D]<<"\n";return 0;}
