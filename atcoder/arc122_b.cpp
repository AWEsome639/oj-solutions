#include <cstdio>
#include <algorithm>
typedef long long ll;
int main(){int n;scanf("%d",&n);static ll a[100005];for(int i=0;i<n;i++)scanf("%lld",&a[i]);std::sort(a,a+n);double S=0;for(int i=0;i<n;i++)S+=(double)a[i];double pre=0,best=1e300;for(int j=0;j<n;j++){pre+=a[j];double x=a[j]/2.0;double cost=x+(S-pre-2.0*x*(n-1-j))/(double)n;if(cost<best)best=cost;}printf("%.12f\n",best);return 0;}
