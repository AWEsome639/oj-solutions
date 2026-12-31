#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<long long> a(n+1);
for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
long long best=-1000000000LL;
for(int i=1;i<=n;i++){
  long long bestAoki=-1000000000000LL,bestTaka=0;int bestJ=-1;
  for(int j=1;j<=n;j++){
    if(j==i)continue;
    int l=std::min(i,j),r=std::max(i,j);
    long long taka=0,aoki=0;int k=0;
    for(int x=l;x<=r;x++){k++;if(k%2==1)taka+=a[x];else aoki+=a[x];}
    if(aoki>bestAoki||(aoki==bestAoki&&j<bestJ)){bestAoki=aoki;bestTaka=taka;bestJ=j;}
  }
  if(bestJ>0)best=std::max(best,bestTaka);
}
printf("%lld\n",best);return 0;}
