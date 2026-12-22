#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){ll N;if(scanf("%lld",&N)!=1)return 0;
 // factorize
 vector<pair<ll,int>> fac;ll n=N;
 for(ll p=2;p*p<=n;p+=(p==2?1:2)){if(n%p==0){int e=0;while(n%p==0){n/=p;e++;}fac.push_back(make_pair(p,e));}}
 if(n>1)fac.push_back(make_pair(n,1));
 // generate divisors
 vector<ll> divs;divs.push_back(1);
 for(size_t i=0;i<fac.size();i++){ll p=fac[i].first;int e=fac[i].second;size_t sz=divs.size();ll pw=1;for(int j=1;j<=e;j++){pw*=p;for(size_t t=0;t<sz;t++)divs.push_back(divs[t]*pw);}}
 sort(divs.begin(),divs.end());
 int D=divs.size();
 auto idxOf=[&](ll v)->int{return (int)(lower_bound(divs.begin(),divs.end(),v)-divs.begin());};
 int MAXK=1;while((1LL<<MAXK)<=N&&MAXK<64)MAXK++;MAXK+=2;
 if(MAXK<3)MAXK=3;
 vector<vector<int>> cnt(MAXK+1,vector<int>(D,0));vector<vector<int>> sm(MAXK+1,vector<int>(D,0));
 cnt[0][idxOf(1)]=1;
 // precompute prime powers for generating divisors of M
 for(int di=1;di<D;di++){ll d=divs[di];ll M=N/d;
   // generate divisors of M
   vector<ll> subs;subs.push_back(1);ll mm=M;
   for(size_t i=0;i<fac.size();i++){ll p=fac[i].first;int e=0;while(mm%p==0){mm/=p;e++;}if(e==0)continue;size_t sz=subs.size();ll pw=1;for(int j=1;j<=e;j++){pw*=p;for(size_t t=0;t<sz;t++)subs.push_back(subs[t]*pw);}}
   sort(subs.begin(),subs.end(),greater<ll>());
   for(size_t ii=0;ii<subs.size();ii++){ll s=subs[ii];int is=idxOf(s);ll t=s*d;int it=idxOf(t);ll dm=d%MOD;
     for(int k=0;k<MAXK;k++){int c=cnt[k][is];if(!c)continue;
       cnt[k+1][it]=(cnt[k+1][it]+c)%MOD;
       ll add=sm[k][is]+(ll)c*dm%MOD;if(add>=MOD)add-=MOD;
       sm[k+1][it]=(sm[k+1][it]+(int)add)%MOD;
     }
   }
 }
 // answer: for k>=0: C=cnt[k][idx(N)], S=sm[k][idx(N)]
 // contribution: k! * S + (k+1)! * (S + C)
 vector<ll> fact(MAXK+3,1);for(int i=1;i<(int)fact.size();i++)fact[i]=fact[i-1]*i%MOD;
 ll ans=0;int iN=idxOf(N);
 for(int k=0;k<=MAXK;k++){ll C=cnt[k][iN],S=sm[k][iN];if(!C&&!S)continue;
   ll term=fact[k]*S%MOD;
   ll t2=(S+C)%MOD;term=(term+fact[k+1]*t2)%MOD;
   ans=(ans+term)%MOD;
 }
 printf("%lld\n",ans);return 0;}
