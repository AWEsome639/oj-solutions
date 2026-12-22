#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
ll mulmod(ll a,ll b,ll m){return (ll)((lll)a*b%m);}
ll powmod(ll a,ll e,ll m){ll r=1%m;a%=m;while(e){if(e&1)r=mulmod(r,a,m);a=mulmod(a,a,m);e>>=1;}return r;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;int MAXN=100000;vector<int> primes;vector<bool> comp(MAXN+1,false);for(int i=2;i<=MAXN;i++){if(!comp[i]){primes.push_back(i);if((ll)i*i<=MAXN)for(ll j=(ll)i*i;j<=MAXN;j+=i)comp[j]=true;}}
 while(T--){ll N,R,M;scanf("%lld %lld %lld",&N,&R,&M);if(R>N){printf("0\n");continue;}if(M==1){printf("0\n");continue;}if(R>N-R)R=N-R;ll ans=1%M;for(int p:primes){if(p>N)break;ll e=0;ll n=N;while(n){n/=p;e+=n;}n=R;while(n){n/=p;e-=n;}n=N-R;while(n){n/=p;e-=n;}if(e>0)ans=mulmod(ans,powmod(p,e,M),M);}printf("%lld\n",ans);}return 0;}
