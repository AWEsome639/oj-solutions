#include <cstdio>
#include <vector>
int main(){ int n; long long c; if(scanf("%d %lld",&n,&c)!=2) return 0;
 std::vector<int> a(n); for(int i=0;i<n;i++) scanf("%d",&a[i]);
 long long best=1LL<<60;
 for(int c1=1;c1<=10;c1++) for(int c2=1;c2<=10;c2++){ if(c1==c2) continue;
  long long cost=0;
  for(int i=0;i<n;i++){ int want = (i%2==0)? c1 : c2; if(a[i]!=want) cost+=c; }
  if(cost<best) best=cost;
 }
 printf("%lld\n",best); return 0;}
