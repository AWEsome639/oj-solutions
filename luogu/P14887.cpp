#include <cstdio>
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int n;long long s;if(scanf("%d %lld",&n,&s)!=2)return 0;
 long long a=s,b=s;
 for(int i=0;i<n;i++){long long p;scanf("%lld",&p);if(a<=b)a=(a+p+1)/2;else b=(b+p+1)/2;}
 printf("%lld\n",a>b?a:b);}
return 0;}
