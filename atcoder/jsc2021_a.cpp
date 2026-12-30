#include <cstdio>
#include <algorithm>
int main(){long long x,y,z;if(scanf("%lld %lld %lld",&x,&y,&z)!=3) return 0;
 long long v=(z*y-1)/x;
 if(v<0) v=0;
 printf("%lld\n",v);}
