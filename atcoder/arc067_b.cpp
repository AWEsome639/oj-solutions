#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;long long a,b;if(scanf("%d %lld %lld",&n,&a,&b)!=3)return 0;
std::vector<long long> x(n);for(int i=0;i<n;i++)scanf("%lld",&x[i]);
long long ans=0;
for(int i=0;i+1<n;i++){long long d=x[i+1]-x[i];ans+=std::min(a*d,b);}
printf("%lld\n",ans);return 0;}
