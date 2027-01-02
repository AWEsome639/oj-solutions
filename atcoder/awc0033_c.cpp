#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M,K,T; if(!(cin>>N>>M>>K>>T)) return 0;
 vector<int> C(K); for(int i=0;i<K;i++){cin>>C[i];--C[i];}
 vector<vector<int>> adj(N);
 for(int i=0;i<M;i++){ int u,v; cin>>u>>v; --u;--v; adj[u].push_back(v); adj[v].push_back(u); }
 vector<int> cnt(N,0); vector<char> know(N,0);
 vector<int> q;
 for(int i=0;i<K;i++){ if(!know[C[i]]){know[C[i]]=1; q.push_back(C[i]);} }
 long long total=0; for(int i=0;i<N;i++) if(know[i]) total++;
 size_t h=0;
 while(h<q.size()){
   size_t end=q.size(); vector<int> nxt;
   for(;h<end;h++){ int v=q[h];
     for(int u: adj[v]) if(!know[u]){ cnt[u]++; if(cnt[u]==T) nxt.push_back(u); }
   }
   for(int u: nxt){ know[u]=1; total++; q.push_back(u); }
 }
 cout<<total<<"\n"; return 0;}
