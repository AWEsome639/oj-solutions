#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,S;cin>>N>>S;vector<long long>dp(S+1,-1);dp[0]=0;
for(int i=0;i<N;i++){long long V,C;cin>>V>>C;
 for(int s=S;s>=C;s--)if(dp[s-C]>=0)dp[s]=max(dp[s],dp[s-C]+V);}
cout<<dp[S]<<"\n";return 0;}
