#include <cstdio>
using namespace std;
static int mu[1000001];
static int pr[1000000], pc=0;
static bool comp[1000001];
int main(){
  const int MAXN=1000000;
  mu[1]=1;
  for(int i=2;i<=MAXN;i++){
    if(!comp[i]){ pr[pc++]=i; mu[i]=-1; }
    for(int j=0;j<pc && (long long)i*pr[j]<=MAXN;j++){
      comp[i*pr[j]]=true;
      if(i%pr[j]==0){ mu[i*pr[j]]=0; break; }
      mu[i*pr[j]]=-mu[i];
    }
  }
  int T; if(scanf("%d",&T)!=1) return 0;
  while(T--){
    int n; scanf("%d",&n);
    long long ans=0;
    for(int d=1; d<=n; d++){
      if(!mu[d]) continue;
      long long q = n/d + 1;
      ans += (long long)mu[d] * (q*q*q - 1);
    }
    printf("%lld\n", ans);
  }
  return 0;
}
