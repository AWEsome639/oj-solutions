#include <cstdio>
#include <cstring>
using namespace std;
const int MV = 10000;
int mu[MV+1], pr[MV+1], np;
bool comp[MV+1];
int cnt[MV+1];
int main(){
  mu[1]=1;
  for(int i=2;i<=MV;i++){
    if(!comp[i]){ pr[np++]=i; mu[i]=-1; }
    for(int j=0;j<np && pr[j]*i<=MV;j++){
      int t=pr[j]*i; comp[t]=true;
      if(i%pr[j]==0){ mu[t]=0; break; }
      mu[t]=-mu[i];
    }
  }
  int n;
  while(scanf("%d",&n)==1){
    memset(cnt,0,sizeof(cnt));
    for(int i=0;i<n;i++){ int x; if(scanf("%d",&x)!=1) return 0; if(x<=MV) cnt[x]++; }
    long long ans=0;
    for(int d=1;d<=MV;d++){
      if(mu[d]==0) continue;
      long long c=0;
      for(int m=d;m<=MV;m+=d) c+=cnt[m];
      if(c<4) continue;
      long long f=c*(c-1)*(c-2)*(c-3)/24;
      ans += (long long)mu[d]*f;
    }
    printf("%lld\n",ans);
  }
  return 0;
}
