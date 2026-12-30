#include <cstdio>
#include <cstdlib>
typedef long long ll;
int main(){int n;scanf("%d",&n);ll a[200005],s=0;for(int i=0;i<n;i++){scanf("%lld",&a[i]);s+=a[i];}ll p=0,best=-1;for(int i=0;i+1<n;i++){p+=a[i];ll d=llabs(2*p-s);if(best<0||d<best)best=d;}printf("%lld\n",best);return 0;}
