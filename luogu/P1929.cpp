#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
#include <algorithm>
int main(){int N;if(scanf("%d",&N)!=1)return 0;static long long h[1005];for(int i=1;i<=N;i++)scanf("%lld",&h[i]);
int K=20;std::vector<std::vector<int>> d(N+2,std::vector<int>(K+1,1000000));
using S=std::pair<int,int>;
std::priority_queue<std::pair<int,S>,std::vector<std::pair<int,S>>,std::greater<>> pq;
d[1][0]=0;pq.push({0,{1,0}});
while(!pq.empty()){auto pr=pq.top();pq.pop();int dist=pr.first,r=pr.second.first,k=pr.second.second;
 if(dist>d[r][k])continue;
 if(r==N)continue;
 if(r+1<=N&&h[r+1]==h[r]+1&&dist+1<d[r+1][0]){d[r+1][0]=dist+1;pq.push({dist+1,{r+1,0}});}
 if(r>=2&&k+1<=K&&dist+1<d[r-1][k+1]){d[r-1][k+1]=dist+1;pq.push({dist+1,{r-1,k+1}});}
 if(k>=1){long long lim=h[r]+(1LL<<k);for(int j=r+1;j<=N&&h[j]<=lim;j++)if(dist+1<d[j][0]){d[j][0]=dist+1;pq.push({dist+1,{j,0}});}}}
int best=1000000;for(int k=0;k<=K;k++)best=std::min(best,d[N][k]);
printf("%d\n",best>=1000000?-1:best);return 0;}
