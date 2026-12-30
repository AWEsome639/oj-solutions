#include <cstdio>
static long long gcd(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long g=0;
 for(int i=0;i<n;i++){long long a;scanf("%lld",&a);g=gcd(g,a);}
 printf("%lld\n",g);return 0;}
