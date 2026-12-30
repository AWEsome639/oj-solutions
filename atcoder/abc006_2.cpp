#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
long long a=0,b=0,c=1;
if(n==1)printf("0\n");
else if(n==2)printf("0\n");
else if(n==3)printf("1\n");
else{for(int i=4;i<=n;i++){long long d=(a+b+c)%10007;a=b;b=c;c=d;}printf("%lld\n",c);}
return 0;}
