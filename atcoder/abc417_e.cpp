#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N,M,X,Y;scanf("%d %d %d %d",&N,&M,&X,&Y);vector<vector<int>> adj(N+1);for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);adj[v].push_back(u);}for(int i=1;i<=N;i++)sort(adj[i].begin(),adj[i].end());
 vector<char> vis(N+1,0), reach(N+1,0); vector<int> path; path.push_back(X); vis[X]=1; int cur=X;
 while(cur!=Y){ fill(reach.begin(),reach.end(),0); vector<int> st; st.push_back(Y); reach[Y]=1; while(!st.empty()){int u=st.back();st.pop_back();for(size_t k=0;k<adj[u].size();k++){int w=adj[u][k];if(!vis[w]&&!reach[w]){reach[w]=1;st.push_back(w);}}}
   int nxt=-1; for(size_t k=0;k<adj[cur].size();k++){int w=adj[cur][k]; if(!vis[w]&&reach[w]){nxt=w;break;} }
   if(nxt<0) break;
   path.push_back(nxt); vis[nxt]=1; cur=nxt; }
 for(size_t i=0;i<path.size();i++)printf("%d%c",path[i], i+1==path.size()?'\n':' ');
 } return 0;}
