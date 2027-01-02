#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,K;
if(!(cin>>N>>K)) return 0;
const long long NEG=-(long long)4e18;
vector<long long> dp(K+1, NEG), ndp(K+1, NEG);
dp[0]=0;
for(int i=0;i<N;i++){
  int t; long long a; cin>>t>>a;
  for(int c=0;c<=K;c++) ndp[c]=dp[c];
  if(t==1){
    for(int c=K;c>=1;c--){
      if(dp[c-1]==NEG) continue;
      long long cand=dp[c-1]+a;
      if(cand>ndp[c]) ndp[c]=cand;
    }
  } else {
    for(int c=0;c<=K;c++){
      if(dp[c]==NEG) continue;
      int nc=c-1; if(nc<0) nc=0;
      long long cand=dp[c]+a;
      if(cand>ndp[nc]) ndp[nc]=cand;
    }
  }
  swap(dp,ndp);
}
cout<<max(dp[0],0LL)<<'\n';
return 0;}
