#include <stdio.h>
int main(){long long t,k,a,b;if(scanf("%lld",&t)<1)return 0;while(t--){scanf("%lld%lld%lld",&k,&a,&b);while(a!=b){if(a>b)a=(a-2)/k+1;else b=(b-2)/k+1;}printf("%lld\n",a);}}
