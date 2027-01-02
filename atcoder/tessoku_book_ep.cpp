#include <bits/stdc++.h>
using namespace std;
struct Dinic{
struct E{int to,cap,rev;};
vector<vector<E>>g;vector<int>level,it;
Dinic(int n):g(n),level(n),it(n){}
void add(int a,int b,int c){g[a].push_back({b,c,(int)g[b].size()});g[b].push_back({a,0,(int)g[a].size()-1});}
bool bfs(int s,int t){fill(level.begin(),level.end(),-1);queue<int>q;level[s]=0;q.push(s);
while(!q.empty()){int v=q.front();q.pop();for(auto&e:g[v])if(e.cap>0&&level[e.to]<0){level[e.to]=level[v]+1;q.push(e.to);}}
return level[t]>=0;}
int dfs(int v,int t,int f){if(v==t)return f;for(int&i=it[v];i<(int)g[v].size();i++){E&e=g[v][i];if(e.cap>0&&level[e.to]==level[v]+1){int d=dfs(e.to,t,min(f,e.cap));if(d>0){e.cap-=d;g[e.to][e.rev].cap+=d;return d;}}}return 0;}
int flow(int s,int t){int res=0;while(bfs(s,t)){fill(it.begin(),it.end(),0);while(int f=dfs(s,t,1<<30))res+=f;}return res;}
};
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
int S=0,E=N+1,H0=N+1,SINK=N+25;
Dinic d(N+26);
for(int i=0;i<N;i++){char buf[32];if(scanf("%31s",buf)!=1)return 0;d.add(S,1+i,10);for(int j=0;j<24;j++)if(buf[j]=='1')d.add(1+i,H0+j,1);}
for(int j=0;j<24;j++)d.add(H0+j,SINK,M);
int need=24*M;printf("%s\n",d.flow(S,SINK)>=need?"Yes":"No");return 0;}
