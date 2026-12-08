#include <cstdio>
#include <cmath>
#include <cstring>
int main(){long long a,b,c;scanf("%lld %lld %lld",&a,&b,&c);printf("%d\n",(a+b>c&&a+c>b&&b+c>a)?1:0);}
