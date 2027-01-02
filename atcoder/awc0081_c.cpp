#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M,S0; if(!(cin>>N>>M>>S0)) return 0;
 vector<vector<int>> adj(N+1);
 for(int i=0;i<M;i++){int u,v;cin>>u>>v; adj[u].push_back(v);}
 vector<int> dist(N+1,-1); queue<int> q; dist[S0]=0; q.push(S0);
 while(!q.empty()){int u=q.front();q.pop(); for(int v:adj[u]) if(dist[v]<0){dist[v]=dist[u]+1;q.push(v);} }
 int best=0; bool ok=true;
 for(int i=1;i<=N;i++){ if(dist[i]<0){ok=false;break;} if(dist[i]>best) best=dist[i]; }
 if(!ok) cout<<-1<<"\n"; else cout<<best<<"\n";
 return 0;}
