#include <cstdio>
int main(){int n;scanf("%d",&n);long long lost=0;
for(int i=0;i<n;i++){long long a,b;char s[16];scanf("%lld %lld %15s",&a,&b,s);if(s[0]=='k')lost+=b-a;}
printf("%lld\n",lost);return 0;}
