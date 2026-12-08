#include <cstdio>
#include <cmath>
#include <vector>
#include <set>
int main(){double dD,dR;if(scanf("%lf %lf",&dD,&dR)!=2)return 0;int n;if(scanf("%d",&n)!=1)return 0;
int tot=n+2;static double X[1005],Y[1005];for(int i=1;i<=n;i++)scanf("%lf %lf",&X[i],&Y[i]);
std::set<std::pair<int,int>> rome;int u,v;
while(scanf("%d %d",&u,&v)==2){if(u==0&&v==0)break;if(u>v)std::swap(u,v);rome.insert({u,v});}
if(scanf("%lf %lf",&X[n+1],&Y[n+1])!=2)return 0;if(scanf("%lf %lf",&X[n+2],&Y[n+2])!=2)return 0;
static double dist[1005];static bool done[1005];for(int i=1;i<=tot;i++){dist[i]=1e18;done[i]=false;}
int S=n+1,T=n+2;dist[S]=0;
for(int it=0;it<tot;it++){int sel=-1;for(int i=1;i<=tot;i++)if(!done[i]&&(sel<0||dist[i]<dist[sel]))sel=i;
 if(sel<0||dist[sel]>=1e18)break;done[sel]=true;
 for(int j=1;j<=tot;j++){if(done[j]||j==sel)continue;double d=hypot(X[sel]-X[j],Y[sel]-Y[j]);
  int a=sel,b=j;if(a>b)std::swap(a,b);double w=d*(rome.count({a,b})?dR:dD);
  if(dist[sel]+w<dist[j])dist[j]=dist[sel]+w;}}
printf("%.4f\n",dist[T]);return 0;}
