#include <cstdio>
int main(){long long n,m;if(scanf("%lld %lld",&n,&m)!=2)return 0;
long long ans;
if(n==1&&m==1) ans=1;
else if(n==1) ans=m-2;
else if(m==1) ans=n-2;
else ans=(n-2)*(m-2);
printf("%lld\n",ans);return 0;}
