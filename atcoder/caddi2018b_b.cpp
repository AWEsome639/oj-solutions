#include <cstdio>
int main(){int n;long long h,w;if(scanf("%d %lld %lld",&n,&h,&w)!=3) return 0;
 int c=0;for(int i=0;i<n;i++){long long a,b;scanf("%lld %lld",&a,&b);if(a>=h&&b>=w)c++;}
 printf("%d\n",c);}
