#include <cstdio>
#include <vector>
int main(){int n;long long t;if(scanf("%d %lld",&n,&t)!=2)return 0;
std::vector<long long> a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
long long ans=t;
for(int i=1;i<n;i++) ans+=std::min(t,a[i]-a[i-1]);
printf("%lld\n",ans);return 0;}
