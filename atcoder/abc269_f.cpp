#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll cntP(ll L,ll R,int t){if(L>R)return 0;ll c=R-L+1;if(t==(L&1))return (c+1)/2;return c/2;}
ll sumP(ll L,ll R,int t){if(L>R)return 0;ll first=(L&1)==t?L:L+1;if(first>R)return 0;ll c=(R-first)/2+1;return (first+first+(c-1)*2)/2%MOD*1%MOD*c%MOD;}
int main(){ll N,M;int Q;scanf("%lld %lld",&N,&M);scanf("%d",&Q);
 while(Q--){ll A,B,C,D;scanf("%lld %lld %lld %lld",&A,&B,&C,&D);
  ll ans=0;
  for(int t=0;t<2;t++){
    ll cp=cntP(A,B,t)%MOD; if(!cp)continue;
    ll cq=cntP(C,D,t)%MOD, sq=sumP(C,D,t)%MOD;
    ll sp=sumP(A,B,t)%MOD;
    ll term=(cp*sq)%MOD;
    term=(term + M%MOD*((cq%MOD*((sp-cp)%MOD+MOD)%MOD)%MOD)%MOD)%MOD;
    ans=(ans+term)%MOD;
  }
  printf("%lld\n",ans);}
 return 0;}
