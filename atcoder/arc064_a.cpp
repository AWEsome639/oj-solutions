#include <cstdio>
#include <vector>
int main(){int N;long long x;if(scanf("%d %lld",&N,&x)!=2)return 0;std::vector<long long> a(N);
for(int i=0;i<N;i++)scanf("%lld",&a[i]);
long long ans=0;
for(int i=1;i<N;i++){long long need=a[i]+a[i-1]-x;if(need<=0)continue;
 long long d=std::min(need,a[i]);a[i]-=d;ans+=d;need-=d;a[i-1]-=need;ans+=need;}
printf("%lld\n",ans);return 0;}