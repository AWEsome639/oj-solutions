#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; long long S,T;
if(!(cin>>N>>S>>T)) return 0;
long long cap=S-T;
vector<long long> dp(cap+1, LLONG_MIN/4);
dp[0]=0;
for(int i=0;i<N;i++){
  long long c,v; cin>>c>>v;
  if(c>cap) continue;
  for(long long j=cap;j>=c;j--){
    if(dp[j-c]<LLONG_MIN/8) continue;
    long long cand=dp[j-c]+v;
    if(cand>dp[j]) dp[j]=cand;
  }
}
long long best=0;
for(long long j=0;j<=cap;j++) if(dp[j]>best) best=dp[j];
cout<<best<<'\n';
return 0;}
