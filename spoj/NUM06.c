#include <stdio.h>
int main(){long long m,n;while(scanf("%lld %lld",&m,&n)==2){if(m==0&&n==0)break;long long a=m,b=n;while(b){long long t=a%b;a=b;b=t;}printf("%lld\n",a);}return 0;}
