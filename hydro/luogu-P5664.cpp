#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;vector<vector<int>> a(n,vector<int>(m));vector<ll> S(n,0);
 for(int i=0;i<n;i++)for(int j=0;j<m;j++){scanf("%d",&a[i][j]);S[i]=(S[i]+a[i][j])%MOD;}
 ll total=1;for(int i=0;i<n;i++)total=total*((1+S[i])%MOD)%MOD;total=(total-1+MOD)%MOD;
 int off=n;vector<ll> dp(2*n+3),ndp(2*n+3);ll badsum=0;
 for(int j=0;j<m;j++){
   fill(dp.begin(),dp.end(),0);dp[off]=1;
   for(int i=0;i<n;i++){fill(ndp.begin(),ndp.end(),0);
     ll aj=a[i][j];ll other=(S[i]-aj)%MOD;if(other<0)other+=MOD;
     for(int x=-i;x<=i;x++){ll v=dp[x+off];if(!v)continue;
       ndp[x+off]=(ndp[x+off]+v)%MOD;
       ndp[x+1+off]=(ndp[x+1+off]+v*aj)%MOD;
       ndp[x-1+off]=(ndp[x-1+off]+v*other)%MOD;
     }
     dp.swap(ndp);
   }
   ll bad=0;for(int x=1;x<=n;x++)bad=(bad+dp[x+off])%MOD;
   badsum=(badsum+bad)%MOD;
 }
 ll ans=(total-badsum)%MOD;if(ans<0)ans+=MOD;
 printf("%lld\n",ans);return 0;}
