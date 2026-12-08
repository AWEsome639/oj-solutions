#include <cstdio>
#include <cmath>
#include <cstring>
int main(){long long a,b,c;scanf("%lld %lld %lld",&a,&b,&c);long long m=a>b?a:b;if(c>m)m=c;printf("%lld\n",m);}
