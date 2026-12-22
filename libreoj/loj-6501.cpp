#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll pw(ll a,ll b){ll r=1;a%=MOD;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;vector<pair<int,int>> qs(T);int mx=0;for(int i=0;i<T;i++){int n,m;scanf("%d %d",&n,&m);qs[i]=make_pair(n,m);if(n>mx)mx=n;}
 vector<ll> fact(mx+1),invf(mx+1),p2(mx+1);fact[0]=1;for(int i=1;i<=mx;i++)fact[i]=fact[i-1]*i%MOD;invf[mx]=pw(fact[mx],MOD-2);for(int i=mx;i>=1;i--)invf[i-1]=invf[i]*i%MOD;p2[0]=1;for(int i=1;i<=mx;i++)p2[i]=p2[i-1]*2%MOD;
 string out;out.reserve((size_t)T*12);
 for(int i=0;i<T;i++){int n=qs[i].first,m=qs[i].second;ll ans=fact[n]*invf[m]%MOD*invf[n-m]%MOD*p2[n-m]%MOD;out+=to_string(ans);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
