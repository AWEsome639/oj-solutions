#include <cstdio>
#include <algorithm>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;std::vector<long long>a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
std::sort(a.begin(),a.end(),[](long long x,long long y){return x>y;});long long s=0;for(int i=0;i<n;i+=2)s+=a[i];printf("%lld\n",s);return 0;}
