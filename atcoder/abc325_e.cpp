#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;long long A,B,C;if(scanf("%d %lld %lld %lld",&n,&A,&B,&C)!=4)return 0;
std::vector<std::vector<long long>> d(n,std::vector<long long>(n));
for(int i=0;i<n;i++)for(int j=0;j<n;j++)scanf("%lld",&d[i][j]);
const long long INF=4000000000000000000LL;
std::vector<long long> dc(n,INF),dt(n,INF);
std::vector<char> used(n,0);
dc[0]=0;
for(int it=0;it<n;it++){int u=-1;for(int i=0;i<n;i++)if(!used[i]&&(u<0||dc[i]<dc[u]))u=i;
  if(u<0||dc[u]==INF)break;used[u]=1;
  for(int v=0;v<n;v++){long long nd=dc[u]+d[u][v]*A;if(nd<dc[v])dc[v]=nd;}}
std::fill(used.begin(),used.end(),0);
dt[n-1]=0;
for(int it=0;it<n;it++){int u=-1;for(int i=0;i<n;i++)if(!used[i]&&(u<0||dt[i]<dt[u]))u=i;
  if(u<0||dt[u]==INF)break;used[u]=1;
  for(int v=0;v<n;v++){long long nd=dt[u]+d[u][v]*B+C;if(nd<dt[v])dt[v]=nd;}}
long long ans=INF;for(int i=0;i<n;i++)if(dc[i]<INF&&dt[i]<INF)ans=std::min(ans,dc[i]+dt[i]);
printf("%lld\n",ans);return 0;}
