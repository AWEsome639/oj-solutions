#include <cstdio>
int main(){long long x,y,a,b;if(scanf("%lld %lld %lld %lld",&x,&y,&a,&b)!=4)return 0;
if(a==1){printf("%lld\n",(y-1-x)/b);return 0;}
long long ans=0;
while(x<y){ if(x<= (y-1)/a && x*a < x+b){ x*=a; ans++; } else break; }
ans += (y-1-x)/b;
printf("%lld\n",ans);return 0;}
