#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
long long sum=0,mi=1LL<<62;int neg=0;
for(int i=0;i<n;i++){long long a;scanf("%lld",&a);
 long long v=a<0?-a:a;sum+=v;if(v<mi)mi=v;if(a<0)neg++;}
if(neg%2)sum-=2*mi;
printf("%lld\n",sum);
return 0;}
