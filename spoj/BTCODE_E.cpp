#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
ll pw(ll b,ll e){ ll r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int n; ll x0,d;
    scanf("%d %lld %lld",&n,&x0,&d);
    vector<ll> cur(n+1), w(n+1);
    for(int i=0;i<=n;i++) scanf("%lld",&cur[i]);
    for(int k=0;k<=n;k++){
      w[k]=cur[0];
      for(int i=0;i<n-k;i++) cur[i]=((cur[i+1]-cur[i])%MOD+MOD)%MOD;
    }
    vector<ll> res(n+1,0), p(n+1,0);
    p[0]=1; // P_0
    ll invd = pw(d,MOD-2);
    for(int k=0;k<=n;k++){
      if(k>0){
        ll c = ((x0 + (ll)(k-1)*d)%MOD+MOD)%MOD;
        // p *= (x - c)
        vector<ll> q(k+1,0);
        for(int i=0;i<k;i++){
          q[i+1] = (q[i+1] + p[i])%MOD;
          q[i] = (q[i] - p[i]*c)%MOD;
        }
        ll f = pw(k,MOD-2)*invd%MOD;
        for(int i=0;i<=k;i++) p[i] = ((q[i]%MOD+MOD)%MOD)*f%MOD;
      }
      for(int i=0;i<=k;i++) res[i] = (res[i] + w[k]*p[i])%MOD;
    }
    for(int i=0;i<=n;i++) printf("%lld%c", ((res[i]%MOD)+MOD)%MOD, i==n?'\n':' ');
  }
  return 0;
}
