#include <cstdio>
#include <algorithm>
const long long MOD=1000000007LL;
long long a[100005];
int main(){
  int n; scanf("%d",&n);
  for(int i=0;i<n;i++) scanf("%lld",&a[i]);
  std::sort(a,a+n);
  long long ans=1, prev=0;
  for(int i=0;i<n;i++){ ans = ans%MOD * ((a[i]-prev+1)%MOD) % MOD; prev=a[i]; }
  printf("%lld\n",ans);
}
