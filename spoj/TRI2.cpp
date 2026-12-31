#include <stdio.h>
#define M 1000000007u
unsigned v[5000001],u[5000001],w[5000001];
int main(){int p,q,k,n=5000000,i=0;
w[0]=1;for(p=1;p<=n;p++)w[p]=w[p-1]*2ull%M;
for(p=3;p<=n;p++){unsigned c=(unsigned)((((p&1)?(p+3ull)*(p+3):(p+0ull)*p)+24)/48%M+M-v[p])%M;
for(q=p,k=0;q<=n;q+=p)u[q]=(u[q]+1ull*c*w[k++])%M,v[q]=(v[q]+c)%M;}
while(scanf("%d",&p)>0)printf("Case %d: %u\n",++i,u[p]);}
