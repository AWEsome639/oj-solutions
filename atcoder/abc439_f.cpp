#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int N;
// fenwicks: up[d+1], down[d+1]
long long fu[3]={0,0,0}, fd[3]={0,0,0};
struct BIT{long long t[300010];void init(int n){for(int i=0;i<=n+1;i++)t[i]=0;}
 void add(int i,long long v){for(;i<=N+1;i+=i&-i){t[i]=(t[i]+v)%MOD;}}
 long long sum(int i){long long s=0;for(;i>0;i-=i&-i)s=(s+t[i])%MOD;return s;}};
BIT bu[3],bd[3],ball;
int main(){scanf("%d",&N);
 for(int i=0;i<3;i++){bu[i].init(N);bd[i].init(N);}
 ball.init(N);
 long long ans=0;
 for(int i=1;i<=N;i++){int v;scanf("%d",&v);
   long long lessAll=ball.sum(v-1), greaterAll=(ball.sum(N)-ball.sum(v)+MOD)%MOD;
   long long lU[3],lD[3],gU[3],gD[3];
   for(int d=0;d<3;d++){lU[d]=bu[d].sum(v-1);lD[d]=bd[d].sum(v-1);
     gU[d]=(bu[d].sum(N)-bu[d].sum(v)+MOD)%MOD;gD[d]=(bd[d].sum(N)-bd[d].sum(v)+MOD)%MOD;}
   vector<long long> nU(3,0),nD(3,0);
   for(int d=0;d<3;d++){nU[d]=(nU[d]+lU[d])%MOD;nD[d]=(nD[d]+gD[d])%MOD;}
   nU[1]=(nU[1]+lessAll)%MOD;
   nD[1]=(nD[1]+greaterAll)%MOD;
   // maxima: up -> down, d+1
   for(int d=0;d<3;d++){ if(gU[d]){int nd=min(2,d+1); nD[nd]=(nD[nd]+gU[d])%MOD;} }
   // minima: down -> up, d-1
   for(int d=0;d<3;d++){ if(lD[d]){int nd=max(0,d-1); nU[nd]=(nU[nd]+lD[d])%MOD;} }
   for(int d=0;d<3;d++){ if(nU[d])bu[d].add(v,nU[d]); if(nD[d])bd[d].add(v,nD[d]); }
   ball.add(v,1);
   ans=(ans+nU[2]+nD[2])%MOD;
 }
 printf("%lld\n",ans);return 0;}
