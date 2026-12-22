#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;
static ll fact[100005], invfact[100005];
static ll pw(ll a,ll e){ll r=1;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){fact[0]=1;for(int i=1;i<=100000;i++)fact[i]=fact[i-1]*i%MOD;invfact[100000]=pw(fact[100000],MOD-2);for(int i=100000;i>=1;i--)invfact[i-1]=invfact[i]*i%MOD;
 int t;if(scanf("%d",&t)!=1)return 0;string out;out.reserve((size_t)t*11);char buf[16];while(t--){int n,k;scanf("%d %d",&n,&k);ll r=fact[n]*invfact[k]%MOD*invfact[n-k]%MOD;int l=sprintf(buf,"%lld\n",r);out.append(buf,l);if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
