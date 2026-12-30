#include <cstdio>
int main(){int n;scanf("%d",&n);long long s=0;for(int i=0;i<n;i++){int x;scanf("%d",&x);if(i%2==0)s+=x;}
printf("%lld\n",s);return 0;}
