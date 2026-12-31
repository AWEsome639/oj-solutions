#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<long long> A(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);
std::vector<std::vector<int>> g(N+1);for(int i=0;i<M;i++){int x,y;scanf("%d %d",&x,&y);g[x].push_back(y);}
const long long INF=4000000000000000000LL;
std::vector<long long> best(N+1,INF);
long long ans=-INF;
for(int v=1;v<=N;v++){
 if(best[v]<INF){long long cand=A[v]-best[v];if(cand>ans)ans=cand;}
 long long p=best[v]<A[v]?best[v]:A[v];
 for(int u:g[v])if(p<best[u])best[u]=p;
}
printf("%lld\n",ans);return 0;}