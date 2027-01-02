#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;string s;cin>>s;vector<long long> dp(N+1,0);dp[0]=1;
for(int i=1;i<=N;i++){if(s[i-1]!='.')continue;long long v=0;
 for(int k=1;k<=3;k++)if(i-k>=0)v=(v+dp[i-k])%MOD;
 dp[i]=v;}
cout<<dp[N]%MOD<<"\n";return 0;}
