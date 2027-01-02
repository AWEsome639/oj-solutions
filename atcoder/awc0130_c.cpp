#include <cstdio>
#include <iostream>
#include <vector>
using namespace std;
const long long MOD=1000000007LL;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,K;cin>>N>>K;vector<long long>dp(K,0);dp[0]=1;
 for(int i=0;i<N;i++){long long a;cin>>a;int r=(int)(a%K);
  vector<long long>nd(K);
  for(int j=0;j<K;j++)if(dp[j]){nd[j]=(nd[j]+dp[j])%MOD;int nj=(j+r)%K;nd[nj]=(nd[nj]+dp[j])%MOD;}
  dp=nd;}
 long long ans=(dp[0]-1+MOD)%MOD;
 cout<<ans<<endl;return 0;}
