#include <cstdio>
int main(){long long s,p;if(scanf("%lld %lld",&s,&p)!=2)return 0;
for(long long i=1;i*i<=p;i++){if(p%i==0&&i+p/i==s){printf("Yes\n");return 0;}}
printf("No\n");return 0;}
