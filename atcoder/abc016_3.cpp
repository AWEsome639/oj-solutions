#include <cstdio>
int g[12][12];
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);--a;--b;g[a][b]=g[b][a]=1;}
for(int v=0;v<n;v++){int c=0;
 for(int u=0;u<n;u++){if(u==v||g[v][u])continue;
  bool ok=false;for(int w=0;w<n;w++)if(g[v][w]&&g[w][u])ok=true;
  if(ok)c++;}
 printf("%d\n",c);}
return 0;}
