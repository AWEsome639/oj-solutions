#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;long long k;if(scanf("%d %lld",&n,&k)!=2)return 0;
std::vector<long long> a(n);for(int i=0;i<n;i++)scanf("%lld",&a[i]);
if(k>0){ std::sort(a.begin(),a.end()); }
else {
  std::sort(a.begin(),a.end(),std::greater<long long>());
  long long s=0; bool ok=true;
  for(int i=0;i<n;i++){ s+=a[i]; if(s<k){ ok=false; break; } }
  if(!ok){ printf("No\n"); return 0; }
}
printf("Yes\n");
for(int i=0;i<n;i++) printf("%lld%c",a[i], i==n-1?'\n':' ');
return 0;}
