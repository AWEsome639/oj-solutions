#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cstdlib>
struct B{int h,w;};
int main(){int n,k;if(scanf("%d %d",&n,&k)!=2)return 0;static B a[128];
for(int i=1;i<=n;i++)scanf("%d %d",&a[i].h,&a[i].w);
std::sort(a+1,a+n+1,[](const B&x,const B&y){return x.h<y.h;});
int m=n-k;const int INF=1e9;static int f[128][128];
for(int i=0;i<=n;i++)for(int j=0;j<=m;j++)f[i][j]=INF;
for(int i=1;i<=n;i++)f[i][1]=0;
for(int j=2;j<=m;j++)for(int i=1;i<=n;i++)for(int p=1;p<i;p++){
 int add=abs(a[i].w-a[p].w);
 if(f[p][j-1]+add<f[i][j])f[i][j]=f[p][j-1]+add;}
int best=INF;for(int i=1;i<=n;i++)if(f[i][m]<best)best=f[i][m];
printf("%d\n",best);return 0;}
