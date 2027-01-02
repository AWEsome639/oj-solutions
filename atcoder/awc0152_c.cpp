#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int main(){int N,K; if(scanf("%d %d",&N,&K)!=2)return 0;
 vector<long long> dp(K,0); dp[0]=1;
 for(int i=0;i<N;i++){long long a; scanf("%lld",&a); int r=(int)(a%K);
  if(r==0){ for(int j=0;j<K;j++) dp[j]=dp[j]*2%MOD; }
  else { vector<long long> nd(K,0);
   for(int j=0;j<K;j++){ if(dp[j]==0) continue; int nj=j+r; if(nj>=K) nj-=K;
     nd[j]=(nd[j]+dp[j])%MOD; nd[nj]=(nd[nj]+dp[j])%MOD; }
   dp.swap(nd); }
 }
 long long ans=(dp[0]-1+MOD)%MOD; printf("%lld\n",ans); return 0;}
