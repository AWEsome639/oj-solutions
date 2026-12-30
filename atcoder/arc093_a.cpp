#include <cstdio>
#include <cstdlib>
long long a[100005];
int main(){
  int n; scanf("%d",&n);
  for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
  a[0]=0; a[n+1]=0;
  long long tot=0;
  for(int i=0;i<=n;i++) tot += llabs(a[i+1]-a[i]);
  for(int i=1;i<=n;i++){
    long long v = tot - llabs(a[i]-a[i-1]) - llabs(a[i+1]-a[i]) + llabs(a[i+1]-a[i-1]);
    printf("%lld\n",v);
  }
}
