#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll K;cin>>N>>K;vector<ll>A(N);for(auto&x:A)cin>>x;
 sort(A.begin(),A.end());
 vector<int>dp(N+1,0);
 for(int i=1;i<=N;i++){
  dp[i]=dp[i-1];
  if(i>=2&&A[i-1]-A[i-2]<=K)dp[i]=max(dp[i],dp[i-2]+1);
 }
 cout<<dp[N]<<endl;return 0;}
