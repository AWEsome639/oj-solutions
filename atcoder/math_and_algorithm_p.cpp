#include <cstdio>
long long g(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){int n;scanf("%d",&n);long long r=0,x;for(int i=0;i<n;i++){scanf("%lld",&x);r=g(r,x);}printf("%lld\n",r);return 0;}
