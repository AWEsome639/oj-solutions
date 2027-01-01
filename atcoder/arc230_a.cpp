#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll b,ll e){ ll r=1; b%=MOD; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
  vector<vector<int>> g(n+1);
  vector<int> eu(n),ev(n);
  for(int i=0;i<n-1;i++){ int u,v; scanf("%d %d",&u,&v); eu[i]=u; ev[i]=v; g[u].push_back(v); g[v].push_back(u); }
  /* subtree sizes: iterative DFS from 1 */
  vector<int> par(n+1,0), ord; ord.reserve(n); vector<char> vis(n+1,0);
  vector<int> st; st.push_back(1); vis[1]=1; par[1]=0;
  while(!st.empty()){ int u=st.back(); st.pop_back(); ord.push_back(u); for(int w:g[u]) if(!vis[w]){ vis[w]=1; par[w]=u; st.push_back(w); } }
  vector<int> sz(n+1,1);
  for(int i=n-1;i>=0;i--){ int u=ord[i]; if(par[u]) sz[par[u]]+=sz[u]; }
  /* binomials */
  vector<ll> C(n+1), fact(n+1), inv_fact(n+1);
  fact[0]=1; for(int i=1;i<=n;i++) fact[i]=fact[i-1]*i%MOD;
  inv_fact[n]=pw(fact[n],MOD-2); for(int i=n;i>=1;i--) inv_fact[i-1]=inv_fact[i]*i%MOD;
  for(int u=0;u<=n;u++) C[u]=fact[n]*inv_fact[u]%MOD*inv_fact[n-u]%MOD;
  vector<ll> S1(n+2,0), S2(n+2,0);   /* S1[t]=sum_{u<t} C, S2[t]=sum_{u<t} u*C */
  for(int t=1;t<=n+1;t++){ S1[t]=(S1[t-1]+C[t-1])%MOD; S2[t]=(S2[t-1]+(ll)(t-1)%MOD*C[t-1])%MOD; }
  ll inv2=pw(2,MOD-2);
  ll NK = (ll)(n%MOD)*pw(2,n-1)%MOD;   /* sum over all subsets of |S| */
  auto Tof = [&](int b)->ll{
    ll low = ((ll)b%MOD*S1[b]%MOD - S2[b]%MOD + MOD)%MOD;
    ll high= (((S2[n+1]-S2[b+1])%MOD+MOD)%MOD - (ll)b%MOD*(((S1[n+1]-S1[b+1])%MOD+MOD)%MOD)%MOD + MOD)%MOD;
    ll F=(low+high)%MOD;
    return ((NK-F+MOD)%MOD)*inv2%MOD;
  };
  ll ans=0;
  for(int i=0;i<n-1;i++){
    int u=eu[i],v=ev[i]; int a = (par[u]==v)? sz[u] : sz[v];
    ans=(ans+Tof(n-a))%MOD;
  }
  printf("%lld\n",ans);
  return 0;
}
