#include <cstdio>
#include <algorithm>
long long x[200005], s[200005];
int main(){
  int n; scanf("%d",&n);
  for(int i=0;i<n;i++){ scanf("%lld",&x[i]); s[i]=x[i]; }
  std::sort(s,s+n);
  long long lo=s[n/2-1], hi=s[n/2];
  for(int i=0;i<n;i++){
    long long v = (x[i]<=lo) ? hi : lo;
    printf("%lld\n",v);
  }
}
