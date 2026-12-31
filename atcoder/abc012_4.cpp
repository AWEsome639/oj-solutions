#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<std::vector<long long>> d(N+1,std::vector<long long>(N+1,1000000000LL));
for(int i=1;i<=N;i++)d[i][i]=0;
for(int i=0;i<M;i++){int a,b;long long t;scanf("%d %d %lld",&a,&b,&t);if(t<d[a][b]){d[a][b]=t;d[b][a]=t;}}
for(int k=1;k<=N;k++)for(int i=1;i<=N;i++)for(int j=1;j<=N;j++)if(d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];
long long ans=1000000000LL;
for(int i=1;i<=N;i++){long long mx=0;for(int j=1;j<=N;j++)if(d[i][j]>mx)mx=d[i][j];if(mx<ans)ans=mx;}
printf("%lld\n",ans);return 0;}