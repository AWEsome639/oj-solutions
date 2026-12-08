// P1495 【模板】中国剩余定理（CRT）：求最小的非负 x 满足 x ≡ b_i (mod a_i)，a_i 两两互质
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
static ll exgcd(ll a,ll b,ll &x,ll &y){ if(!b){ x=1;y=0; return a; } ll d=exgcd(b,a%b,y,x); y-=a/b*x; return d; }
static ll inv_mod(ll a,ll mod){ ll x,y; exgcd(a,mod,x,y); x%=mod; if(x<0) x+=mod; return x; }
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
  vector<ll> a(n), b(n);
  lll M=1;
  for(int i=0;i<n;i++){ scanf("%lld %lld",&a[i],&b[i]); M*=a[i]; }
  lll ans=0;
  for(int i=0;i<n;i++){
    lll Mi = M/a[i];
    ll t = inv_mod((ll)(Mi % a[i]), a[i]);
    ans += (lll)b[i] * (Mi % M) % M * t % M;
    ans %= M;
  }
  printf("%lld\n", (ll)ans);
  return 0; }
