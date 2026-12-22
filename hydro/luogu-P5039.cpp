#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Dinic{
  struct E{int to,rev;ll cap;};
  int n;vector<vector<E>> g;vector<int> level,it;
  Dinic(int n):n(n),g(n+1),level(n+1),it(n+1){}
  void addDir(int u,int v,ll c){E a{v,(int)g[v].size(),c};E b{u,(int)g[u].size(),0};g[u].push_back(a);g[v].push_back(b);}
  void addUndir(int u,int v,ll c){addDir(u,v,c);addDir(v,u,c);}
  bool bfs(int s,int t){fill(level.begin(),level.end(),-1);queue<int>q;level[s]=0;q.push(s);while(!q.empty()){int u=q.front();q.pop();for(auto&e:g[u])if(e.cap>0&&level[e.to]<0){level[e.to]=level[u]+1;q.push(e.to);}}return level[t]>=0;}
  ll dfs(int u,int t,ll f){if(u==t)return f;for(int&i=it[u];i<(int)g[u].size();i++){E&e=g[u][i];if(e.cap>0&&level[e.to]==level[u]+1){ll d=dfs(e.to,t,min(f,e.cap));if(d>0){e.cap-=d;g[e.to][e.rev].cap+=d;return d;}}}return 0;}
  ll maxflow(int s,int t){ll flow=0;while(bfs(s,t)){fill(it.begin(),it.end(),0);while(ll f=dfs(s,t,4e18))flow+=f;}return flow;}
};
int main(){int n,m,Lab;if(scanf("%d %d %d",&n,&m,&Lab)!=3)return 0;vector<int> X(m+1),Y(m+1);vector<ll> W(m+1);
 for(int i=1;i<=m;i++){scanf("%d %d %lld",&X[i],&Y[i],&W[i]);}
 int ue=X[Lab],ve=Y[Lab];ll we=W[Lab];
 Dinic D(n);
 for(int i=1;i<=m;i++){if(i==Lab)continue;if(W[i]<=we){ll cap=we-W[i]+1;D.addUndir(X[i],Y[i],cap);}}
 printf("%lld\n",D.maxflow(ue,ve));return 0;}
