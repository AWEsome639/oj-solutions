#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;long long s=0;int c=0;
for(int i=0;i<n;i++){int a;scanf("%d",&a);if(a>0){s+=a;c++;}}
printf("%lld\n",c?(s+c-1)/c:0);return 0;}
