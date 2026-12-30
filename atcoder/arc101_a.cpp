#include <cstdio>
#include <algorithm>
using namespace std;
long long x[100005];
int main(){int n,k;scanf("%d %d",&n,&k);
 for(int i=0;i<n;i++)scanf("%lld",&x[i]);
 long long ans=-1;
 for(int i=0;i+k-1<n;i++){
  long long l=x[i],r=x[i+k-1],c;
  if(l>=0)c=r;else if(r<=0)c=-l;else c=min(2*(-l)+r,(-l)+2*r);
  if(ans<0||c<ans)ans=c;
 }
 printf("%lld\n",ans);return 0;}
