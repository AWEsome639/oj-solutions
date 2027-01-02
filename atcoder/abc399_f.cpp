#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
ll C[11][11];
int main(){int N,K;scanf("%d %d",&N,&K);
 for(int i=0;i<=K;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=(C[i-1][j-1]+C[i-1][j])%MOD;}
 vector<ll> P(N+1,0);
 for(int i=1;i<=N;i++){ll x;scanf("%lld",&x);P[i]=(P[i-1]+x)%MOD;}
 ll acc[11];for(int j=0;j<=K;j++)acc[j]=0;
 // l ranges over 0..r-1, term (-P[l])^(K-j)
 ll pw[11]; // powers of -P[l] handled via acc accumulation
 ll ans=0;
 for(int r=1;r<=N;r++){
   // add l=r-1 into acc before using? we need l<r, so add previous l first
   ll v=(MOD-P[r-1])%MOD;ll cur=1;
   for(int j=0;j<=K;j++){acc[j]=(acc[j]+cur)%MOD;cur=cur*v%MOD;}
   ll pr=1;ll sum=0;
   for(int j=0;j<=K;j++){
     sum=(sum+C[K][j]*pr%MOD*acc[K-j])%MOD;
     pr=pr*P[r]%MOD;
   }
   ans=(ans+sum)%MOD;
 }
 printf("%lld\n",ans);return 0;}
