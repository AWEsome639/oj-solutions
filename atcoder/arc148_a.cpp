#include <cstdio>
#include <cstdlib>
typedef long long ll;
ll gcd2(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){int n;scanf("%d",&n);ll a0,x,g=0;scanf("%lld",&a0);for(int i=1;i<n;i++){scanf("%lld",&x);g=gcd2(g,llabs(x-a0));}printf("%d\n",(g==0||g>1)?1:2);return 0;}
