#include <cstdio>
typedef long long ll;
static ll exgcd(ll a,ll b,ll&x,ll&y){if(!b){x=1;y=0;return a;}ll g=exgcd(b,a%b,x,y);ll t=x;x=y;y=t-a/b*y;return g;}
int main(){ll a,b;if(scanf("%lld %lld",&a,&b)!=2)return 0;ll x,y;exgcd(a,b,x,y);
x=(x%b+b)%b;if(x==0)x=b;printf("%lld\n",x);return 0;}
