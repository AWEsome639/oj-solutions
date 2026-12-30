#include <cstdio>
int main(){long long a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;long long c=0;
 while(a!=b){ if(a>b){long long q=(a-1)/b; c+=q; a-=q*b;} else {long long q=(b-1)/a; c+=q; b-=q*a;} }
 printf("%lld\n",c);return 0;}
