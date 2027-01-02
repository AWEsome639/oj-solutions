#include <bits/stdc++.h>
using namespace std;
int N,K;long long X[16],Y[16];
long long cost[(1<<15)+5];
long long dp[(1<<15)+5][16];
int main(){scanf("%d %d",&N,&K);
 for(int i=0;i<N;i++)scanf("%lld %lld",&X[i],&Y[i]);
 for(int mask=1;mask<(1<<N);mask++){
   long long mx=0;
   for(int i=0;i<N;i++){ if(!(mask>>i&1))continue;
     for(int j=i+1;j<N;j++){ if(!(mask>>j&1))continue;
       long long dx=X[i]-X[j],dy=Y[i]-Y[j];long long d=dx*dx+dy*dy; if(d>mx)mx=d;}}
   cost[mask]=mx;
 }
 const long long INF=LLONG_MAX/4;
 for(int mask=0;mask<(1<<N);mask++)for(int k=0;k<=K;k++)dp[mask][k]=INF;
 dp[0][0]=0;
 for(int mask=0;mask<(1<<N);mask++){
   for(int k=0;k<K;k++){
     if(dp[mask][k]>=INF)continue;
     int rem=((1<<N)-1)^mask;
     if(!rem)continue;
     int low=rem&-rem;
     for(int sub=rem;sub;sub=(sub-1)&rem){
       if(!(sub&low))continue;
       long long v=max(dp[mask][k],cost[sub]);
       if(v<dp[mask|sub][k+1])dp[mask|sub][k+1]=v;
     }
   }
 }
 printf("%lld\n",dp[(1<<N)-1][K]);return 0;}
