#include <bits/stdc++.h>
using namespace std;
const int MOD=1000000007;
int main(){int N,K;cin>>N>>K;vector<int>P(N);for(auto&x:P)cin>>x;
 vector<int>dp(K+1,0);dp[0]=1;
 for(int i=0;i<N;i++){for(int j=K;j>=P[i];j--){dp[j]+=dp[j-P[i]];if(dp[j]>=MOD)dp[j]-=MOD;}}
 cout<<dp[K]%MOD<<endl;return 0;}
