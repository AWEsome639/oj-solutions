#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,M;cin>>N>>M;vector<long long> dp(M+1,0);
for(int i=0;i<N;i++){long long R;int T;cin>>R>>T;
 for(int j=M;j>=T;j--){long long v=dp[j-T]+R;if(v>dp[j])dp[j]=v;}}
long long ans=0;for(int j=0;j<=M;j++)if(dp[j]>ans)ans=dp[j];cout<<ans<<"\n";return 0;}
