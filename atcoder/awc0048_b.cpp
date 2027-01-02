#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long>H(N),D(N);for(auto&x:H)cin>>x;for(auto&x:D)cin>>x;
vector<int>cost(N,0);for(int i=0;i<N;i++)cost[i]=(H[i]>0&&D[i]>0)?1:0;
vector<int>dp(N,0);
dp[0]=cost[0];
for(int i=1;i<N;i++){int best=dp[i-1];if(i>=2)best=min(best,dp[i-2]);dp[i]=best+cost[i];}
cout<<dp[N-1]<<"\n";return 0;}
