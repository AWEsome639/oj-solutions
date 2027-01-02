#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
  int N; char S[3005];
  if(scanf("%d",&N)!=1) return 0;
  if(N>1) scanf("%s",S); else S[0]=0;
  const ll INF=(ll)1e18;
  int H=N+1;
  vector<ll> dp(H+2,INF), nd(H+2,INF), pm(H+2,INF), sm(H+2,INF);
  for(int h=1;h<=H;h++) dp[h]=h;
  for(int i=1;i<N;i++){
    pm[0]=INF;
    for(int h=1;h<=H;h++) pm[h]=min(pm[h-1],dp[h]);
    sm[H+1]=INF;
    for(int h=H;h>=1;h--) sm[h]=min(sm[h+1],dp[h]);
    for(int h=1;h<=H;h++) nd[h]=INF;
    if(S[i-1]=='A'){
      for(int h=2;h<=H;h++){ if(pm[h-1]<INF) nd[h]=pm[h-1]+h; }
    } else {
      for(int h=1;h<=H;h++){ if(sm[h+1]<INF) nd[h]=sm[h+1]+h; }
    }
    for(int h=1;h<=H;h++) dp[h]=nd[h];
  }
  ll ans=INF;
  for(int h=1;h<=H;h++) ans=min(ans,dp[h]);
  printf("%lld\n",ans);
  return 0;
}
