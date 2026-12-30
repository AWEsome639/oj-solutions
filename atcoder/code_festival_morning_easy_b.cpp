#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;n--;int b=n/20,p=n%20;int team=(b%2==0)?p+1:20-p;printf("%d\n",team);return 0;}
