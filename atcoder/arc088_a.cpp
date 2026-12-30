#include <cstdio>
int main(){long long x,y;if(scanf("%lld %lld",&x,&y)!=2)return 0;long long c=0,cur=x;
 while(cur<=y){c++;if(cur>y/2)break;cur*=2;}
 printf("%lld\n",c);return 0;}
