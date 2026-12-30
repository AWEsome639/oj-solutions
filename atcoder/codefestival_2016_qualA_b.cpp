#include <cstdio>
int a[100005];
int main(){int n;if(scanf("%d",&n)!=1)return 0;for(int i=1;i<=n;i++)scanf("%d",&a[i]);long long c=0;for(int i=1;i<=n;i++)if(a[a[i]]==i)c++;printf("%lld\n",c/2);return 0;}
