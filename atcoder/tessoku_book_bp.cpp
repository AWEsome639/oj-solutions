#include <bits/stdc++.h>
typedef long long ll;
struct Edge{int to;ll cap;int rev;};
std::vector<Edge> g[405];
void add_edge(int u,int v,ll c){g[u].push_back({v,c,(int)g[v].size()});g[v].push_back({u,0,(int)g[u].size()-1});}
int level[405],iter[405],N;
void bfs(int s){for(int i=1;i<=N;i++)level[i]=-1;std::queue<int> q;level[s]=0;q.push(s);
 while(!q.empty()){int v=q.front();q.pop();for(auto&e:g[v])if(e.cap>0&&level[e.to]<0){level[e.to]=level[v]+1;q.push(e.to);}}}
ll dfs(int v,int t,ll f){if(v==t)return f;
 for(int&i=iter[v];i<(int)g[v].size();i++){Edge&e=g[v][i];
  if(e.cap>0&&level[v]<level[e.to]){ll d=dfs(e.to,t,std::min(f,e.cap));if(d>0){e.cap-=d;g[e.to][e.rev].cap+=d;return d;}}}
 return 0;}
int main(){int M;if(scanf("%d %d",&N,&M)!=2)return 0;
for(int i=0;i<M;i++){int a,b;ll c;scanf("%d %d %lld",&a,&b,&c);add_edge(a,b,c);}
ll flow=0;for(;;){bfs(1);if(level[N]<0)break;for(int i=1;i<=N;i++)iter[i]=0;
 for(;;){ll f=dfs(1,N,(ll)1e18);if(f==0)break;flow+=f;}}
printf("%lld\n",flow);return 0;}
