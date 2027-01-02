#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 vector<long long> T(N); for(int i=0;i<N;i++) cin>>T[i];
 vector<vector<int>> out(N);
 vector<long long> load(N,0);
 for(int i=0;i<M;i++){ int u,v; cin>>u>>v; --u;--v; out[u].push_back(v); load[v]++; }
 vector<char> dead(N,0);
 deque<int> q;
 for(int i=0;i<N;i++) if(load[i]>T[i]){ q.push_back(i); }
 while(!q.empty()){
   int s=q.front(); q.pop_front();
   if(dead[s]) continue;
   if(load[s]<=T[s]) continue;
   dead[s]=1;
   for(int v: out[s]) if(!dead[v]){ load[v]++; if(load[v]>T[v]) q.push_back(v); }
 }
 vector<int> ans;
 for(int i=0;i<N;i++) if(dead[i]) ans.push_back(i+1);
 if(ans.empty()) cout<<-1<<"\n";
 else { for(size_t i=0;i<ans.size();i++){ if(i) cout<<" "; cout<<ans[i]; } cout<<"\n"; }
 return 0;}
