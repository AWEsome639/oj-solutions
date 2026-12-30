#include <cstdio>
int main(){int n;scanf("%d",&n);int a[128];for(int i=0;i<n;i++)scanf("%d",&a[i]);
long long s=0;for(int i=n/2;i<n;i++)s+=a[i];printf("%lld\n",s);return 0;}
