#include <cstdio>
#include <vector>
#include <map>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<long long> a(n+1);std::map<long long,long long> m;long long ans=0;
for(int i=1;i<=n;i++){scanf("%lld",&a[i]);ans+=m[i-a[i]];m[i+a[i]]++;}
printf("%lld\n",ans);return 0;}
