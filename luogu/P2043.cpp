#include <cstdio>
#include <cmath>
#include <cstring>
int main(){long long x;scanf("%lld",&x);int a=(x%3==0),b=(x%5==0),c=(x%7==0);if(a&&b&&c)printf("3 5 7\n");else if(a&&b)printf("3 5\n");else if(a&&c)printf("3 7\n");else if(b&&c)printf("5 7\n");else if(a)printf("3\n");else if(b)printf("5\n");else if(c)printf("7\n");else printf("n\n");}
