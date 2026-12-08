#include <cstdio>
#include <vector>
#include <queue>
int main(){int N;if(scanf("%d",&N)!=1)return 0;static long long L[1005];static std::vector<int> nxt[1005];
for(int i=1;i<=N;i++){int M;if(scanf("%lld %d",&L[i],&M)!=2)break;nxt[i].resize(M);for(int j=0;j<M;j++)scanf("%d",&nxt[i][j]);}
std::vector<char> started(N+1,0);std::priority_queue<std::pair<long long,int>,std::vector<std::pair<long long,int>>,std::greater<>> pq;
long long ans=0;started[1]=1;pq.push({L[1],1});
while(!pq.empty()){auto pr=pq.top();pq.pop();long long ft=pr.first;int cow=pr.second;
 if(ft>ans)ans=ft;
 for(int v:nxt[cow])if(!started[v]){started[v]=1;pq.push({ft+L[v],v});}}
printf("%lld\n",ans);return 0;}
