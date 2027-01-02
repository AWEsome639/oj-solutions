#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<char> broken(N+1,0);
 for(int i=0;i<M;i++){ int b; cin>>b; broken[b]=1; }
 vector<long long> dp(N+1,0); dp[0]=1;
 for(int i=1;i<=N;i++){
   if(broken[i]){ dp[i]=0; continue; }
   long long v=0;
   for(int k=1;k<=3;k++) if(i-k>=0) v+=dp[i-k];
   dp[i]=v%MOD;
 }
 cout<<dp[N]%MOD<<"\n"; return 0;}
