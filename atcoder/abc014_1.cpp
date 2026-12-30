#include <cstdio>
int main(){long long a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;long long r=a%b;printf("%lld\n",r==0?0:b-r);return 0;}
