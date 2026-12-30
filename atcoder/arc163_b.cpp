#include <cstdio>
#include <algorithm>
using namespace std;
long long a[200005];
int main(){int n,m;scanf("%d %d",&n,&m);long long a1,a2;scanf("%lld %lld",&a1,&a2);
 int c=0;for(int i=0;i<n-2;i++)scanf("%lld",&a[c++]);
 sort(a,a+c);long long ans=-1;
 for(int i=0;i+m-1<c;i++){
  long long lo=a[i],hi=a[i+m-1],cost=0;
  if(lo<a1)cost+=a1-lo;
  if(hi>a2)cost+=hi-a2;
  if(ans<0||cost<ans)ans=cost;
 }
 printf("%lld\n",ans);return 0;}
