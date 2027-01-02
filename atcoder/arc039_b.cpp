#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
static ll pw(ll a,ll e){ ll r=1; while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; } return r; }
int main(){ int N,K; cin>>N>>K;
  int MX=N+K+2;
  vector<ll> f(MX+1,1), invf(MX+1,1);
  for(int i=1;i<=MX;i++) f[i]=f[i-1]*i%MOD;
  invf[MX]=pw(f[MX],MOD-2);
  for(int i=MX;i>0;i--) invf[i-1]=invf[i]*i%MOD;
  auto C=[&](int n,int r)->ll{ if(r<0||r>n) return 0; return f[n]*invf[r]%MOD*invf[n-r]%MOD; };
  if(K<N) cout<<C(K+N-1,N-1)<<endl;
  else { int r=K%N; cout<<C(N,r)<<endl; }
  return 0; }
