#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
#include <algorithm>
typedef long long ll;
struct E{int to,rev;ll cap;};
static std::vector<E> g[400000];
static void addEdge(int u,int v,ll c){g[u].push_back({v,(int)g[v].size(),c});g[v].push_back({u,(int)g[u].size()-1,0});}
static int level[400000],iter[400000];
static bool bfs(int s,int t){memset(level,-1,sizeof(level));std::queue<int> q;level[s]=0;q.push(s);
 while(!q.empty()){int u=q.front();q.pop();for(auto&e:g[u])if(e.cap>0&&level[e.to]<0){level[e.to]=level[u]+1;q.push(e.to);}}
 return level[t]>=0;}
static ll dfs(int u,int t,ll f){if(u==t)return f;for(int&i=iter[u];i<(int)g[u].size();i++){E&e=g[u][i];if(e.cap>0&&level[e.to]==level[u]+1){ll d=dfs(e.to,t,std::min(f,e.cap));if(d>0){e.cap-=d;g[e.to][e.rev].cap+=d;return d;}}}return 0;}
static ll maxflow(int s,int t){ll flow=0;while(bfs(s,t)){memset(iter,0,sizeof(iter));while(ll f=dfs(s,t,1LL<<60))flow+=f;}return flow;}
int main(){int N,M;ll X,Y;if(scanf("%d %d %lld %lld",&N,&M,&X,&Y)!=4)return 0;
static char row[4096];int S=0;int redBase=1;int blueBase=1+N;int pairBase=1+N+M;int pid2=0;ll total=0;
int T;
std::vector<int> pr,pc;
for(int i=0;i<N;i++){if(scanf("%s",row)!=1)return 0;for(int j=0;j<M;j++)if(row[j]=='1'){pr.push_back(i);pc.push_back(j);total++;}}
T=pairBase+(int)pr.size();
for(int k=0;k<(int)pr.size();k++){int i=pr[k],j=pc[k];int node=pairBase+k;
 addEdge(S,node,1);addEdge(node,redBase+i,1LL<<50);addEdge(node,blueBase+j,1LL<<50);}
for(int i=0;i<N;i++)addEdge(redBase+i,T,X);
for(int j=0;j<M;j++)addEdge(blueBase+j,T,Y);
ll flow=maxflow(S,T);printf("%lld\n",total-flow);return 0;}
