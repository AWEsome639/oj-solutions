#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<long long> a(n),b(n),c(n);
for(int i=0;i<n;i++)scanf("%lld",&a[i]);
for(int i=0;i<n;i++)scanf("%lld",&b[i]);
for(int i=0;i<n;i++)scanf("%lld",&c[i]);
std::sort(a.begin(),a.end());std::sort(c.begin(),c.end());
long long ans=0;
for(int i=0;i<n;i++){
  long long la=std::lower_bound(a.begin(),a.end(),b[i])-a.begin();
  long long lc=c.end()-std::upper_bound(c.begin(),c.end(),b[i]);
  ans+=la*lc;
}
printf("%lld\n",ans);return 0;}
