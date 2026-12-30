#include <cstdio>
#include <vector>
using namespace std;
int up[61][200005];
int main(){int n;long long K;if(scanf("%d %lld",&n,&K)!=2)return 0;
for(int i=1;i<=n;i++){int a;scanf("%d",&a);up[0][i]=a;}
for(int b=1;b<61;b++)for(int i=1;i<=n;i++)up[b][i]=up[b-1][up[b-1][i]];
int cur=1;for(int b=0;b<61;b++)if((K>>b)&1)cur=up[b][cur];
printf("%d\n",cur);return 0;}
