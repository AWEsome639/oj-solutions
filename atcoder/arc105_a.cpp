#include <cstdio>
int main(){long long a[4];for(int i=0;i<4;i++)scanf("%lld",&a[i]);
long long tot=0;for(int i=0;i<4;i++)tot+=a[i];
for(int m=1;m<15;m++){long long s=0;for(int i=0;i<4;i++)if(m>>i&1)s+=a[i];
if(s*2==tot){printf("Yes\n");return 0;}}
printf("No\n");return 0;}
