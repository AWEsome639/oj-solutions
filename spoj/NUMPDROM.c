#include <stdio.h>
int main(){long long n;if(scanf("%lld",&n)!=1)return 0;long long t=n,r=0;while(t>0){r=r*10+t%10;t/=10;}puts((n<0||r!=n)?"TIDAK":"YA");return 0;}
