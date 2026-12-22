#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=20101009;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;int lim=min(n,m);
 vector<int> g(lim+1,0);vector<char> comp(lim+1,0);vector<int> primes;primes.reserve(lim/10+10);
 g[1]=1;
 for(int i=2;i<=lim;i++){
   if(!comp[i]){primes.push_back(i);ll pp=i%MOD;g[i]=(int)(pp*((1-pp+MOD)%MOD)%MOD);}
   for(size_t j=0;j<primes.size();j++){int p=primes[j];ll ip=(ll)i*p;if(ip>lim)break;comp[(int)ip]=1;
     if(i%p==0){g[(int)ip]=(int)((ll)g[i]*p%MOD);break;}
     else g[(int)ip]=(int)((ll)g[i]*g[p]%MOD);
   }
 }
 for(int i=1;i<=lim;i++){int v=g[i]+g[i-1];if(v>=MOD)v-=MOD;g[i]=v;}
 auto tri=[&](ll t)->ll{ll a=t%MOD,b=(t+1)%MOD;if(a%2==0)a/=2;else b/=2;return a*b%MOD;};
 ll ans=0;ll k=1;
 while(k<=lim){ll v1=n/k,v2=m/k;ll r=min((ll)n/v1,(ll)m/v2);if(r>lim)r=lim;
   ll s=g[(int)r]-g[(int)k-1];if(s<0)s+=MOD;
   ans=(ans+s*tri(v1)%MOD*tri(v2))%MOD;
   k=r+1;
 }
 printf("%lld\n",ans);return 0;}
