#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
const ll MOD=998244353;
ll norm(ll x){x%=MOD; if(x<0)x+=MOD; return x;}
int main(){ll N;scanf("%lld",&N);
 ll ans=0;
 for(ll l=1; l<=N; ){
   ll q=N/l; ll r=N/q;
   ll cnt=r-l+1;
   lll cnt128=cnt; lll sumb128=(lll)(l+r)*cnt128/2;
   ll cntM=cnt%MOD; ll sumbM=(ll)(sumb128%MOD);
   ll term1=norm((q-1)%MOD)*norm(sumbM-cntM)%MOD;
   ll term2=norm((ll)(cntM*(N%MOD)%MOD - (q%MOD)*sumbM%MOD));
   ans=(ans+term1+term2)%MOD;
   l=r+1;
 }
 printf("%lld\n",ans); return 0;}
