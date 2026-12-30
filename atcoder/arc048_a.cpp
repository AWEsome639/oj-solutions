#include <cstdio>
int main(){long long a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;long long d=b-a;if(a<0&&b>0)d-=1;printf("%lld\n",d);return 0;}
