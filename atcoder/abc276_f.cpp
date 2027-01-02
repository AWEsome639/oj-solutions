#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
const int MAXV=200005;
ll cbit[MAXV+2],sbit[MAXV+2];
void add(ll*b,int i,ll v){for(;i<=MAXV;i+=i&-i)b[i]+=v;}
ll sum(ll*b,int i){ll s=0;for(;i>0;i-=i&-i)s+=b[i];return s;}
ll pw(ll b,ll e){ll r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){int N;scanf("%d",&N);
 ll T=0;ll cnt=0,sumAll=0;
 for(int k=1;k<=N;k++){int v;scanf("%d",&v);
   ll c=sum(cbit,v-1),s=sum(sbit,v-1);
   ll sumGreater=(sumAll-s+MOD)%MOD;
   T=(T+2*sumGreater%MOD+ (ll)v%MOD*((2*c+1)%MOD))%MOD;
   add(cbit,v,1);add(sbit,v,v);
   sumAll+=v;cnt++;
   ll den=cnt%MOD*cnt%MOD;
   printf("%lld\n",T*pw(den,MOD-2)%MOD);
 }
 return 0;}
