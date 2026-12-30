#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2) return 0;
 std::vector<int> a(n),b(n>0?n-1:0);
 for(int i=0;i<n;i++) scanf("%d",&a[i]);
 for(int i=0;i<n-1;i++) scanf("%d",&b[i]);
 long long best=-1;
 for(int s=0;s<2;s++){
  long long cost=0;int cur=s;
  for(int i=0;i<n;i++){
   if((a[i]&1)!=cur) cost++;
   if(i<n-1) cur=(b[i]-cur)%2; if(cur<0) cur+=2;
  }
  if(best<0||cost<best) best=cost;
 }
 printf("%lld\n",best);}
