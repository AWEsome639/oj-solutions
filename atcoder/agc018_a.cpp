#include <cstdio>
#include <algorithm>
using namespace std;
long long a[100005];
long long gcd(long long x,long long y){while(y){long long t=x%y;x=y;y=t;}return x;}
int main(){int n;long long K;scanf("%d %lld",&n,&K);
 long long g=0,mx=0;for(int i=0;i<n;i++){scanf("%lld",&a[i]);g=gcd(g,a[i]);mx=max(mx,a[i]);}
 if(K<=mx&&K%g==0)puts("POSSIBLE");else puts("IMPOSSIBLE");return 0;}
