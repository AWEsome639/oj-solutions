#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int> par(N+1,0);vector<vector<int>> ch(N+1);for(int i=2;i<=N;i++){scanf("%d",&par[i]);ch[par[i]].push_back(i);}
 vector<ll>C(N+1),D(N+1);for(int i=1;i<=N;i++)scanf("%lld",&C[i]);ll sumD=0;for(int i=1;i<=N;i++){scanf("%lld",&D[i]);sumD+=D[i];}
 int maxD=(int)sumD;vector<ll> fact(maxD+1),invf(maxD+1);fact[0]=1;for(int i=1;i<=maxD;i++)fact[i]=fact[i-1]*i%MOD;invf[maxD]=pw(fact[maxD],MOD-2);for(int i=maxD;i>=1;i--)invf[i-1]=invf[i]*i%MOD;
 // order via BFS
 vector<int> ord;ord.reserve(N);ord.push_back(1);for(size_t h=0;h<ord.size();h++){int v=ord[h];for(size_t k=0;k<ch[v].size();k++)ord.push_back(ch[v][k]);}
 vector<ll> avail(N+1),need(N+1),W(N+1);
 for(int idx=N-1;idx>=0;idx--){int v=ord[idx];ll av=C[v];ll sumNeed=0;ll w=1;bool ok=true;
   for(size_t k=0;k<ch[v].size();k++){int u=ch[v][k];av+=avail[u];sumNeed+=need[u];w=w*W[u]%MOD;if(W[u]==0)ok=false;}
   avail[v]=av;need[v]=sumNeed+D[v];
   ll pool=av-sumNeed;
   if(pool<D[v]){W[v]=0;continue;}
   if(!ok){W[v]=0;continue;}
   ll prod=1;ll m0=pool%MOD;
   for(ll j=0;j<D[v];j++){ll t=(m0-j)%MOD;if(t<0)t+=MOD;prod=prod*t%MOD;}
   W[v]=w*prod%MOD*invf[D[v]]%MOD;
 }
 printf("%lld\n",W[1]);return 0;}
