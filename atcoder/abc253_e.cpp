#include <cstdio>
#include <vector>
#include <algorithm>
const long long MOD=998244353;
int main(){int n,m,k;if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
std::vector<long long> dp(m+1,1),pre(m+1,0),ndp(m+1,0);
for(int i=2;i<=n;i++){
  pre[0]=0;for(int v=1;v<=m;v++)pre[v]=(pre[v-1]+dp[v])%MOD;
  for(int v=1;v<=m;v++){
    long long s=pre[m];
    if(k>0){
      int L=v-k+1,R=v+k-1;
      if(L<1)L=1;if(R>m)R=m;
      if(L<=R){long long sub=(pre[R]-pre[L-1]+MOD)%MOD;s=(s-sub+MOD)%MOD;}
    }
    ndp[v]=s;
  }
  dp=ndp;
}
long long ans=0;for(int v=1;v<=m;v++)ans=(ans+dp[v])%MOD;
printf("%lld\n",ans);return 0;}
