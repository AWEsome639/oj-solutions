#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,K,Q,T;cin>>N>>M>>K>>Q>>T;
 vector<vector<int>>g(N+1);
 for(int i=0;i<M;i++){int u,v;cin>>u>>v;g[u].push_back(v);g[v].push_back(u);}
 vector<int>S(K);for(auto&x:S)cin>>x;
 vector<char>fire(N+1,0);for(int j=0;j<Q;j++){int p;cin>>p;fire[p]=1;}
 vector<int>dist(N+1,-1);queue<int>q;dist[T]=0;q.push(T);
 while(!q.empty()){int v=q.front();q.pop();for(int w:g[v]){if(fire[w]||w==0)continue;if(dist[w]==-1){dist[w]=dist[v]+1;q.push(w);}}}
 int ans=0;
 for(int s:S){if(fire[s]||dist[s]==-1){cout<<-1<<endl;return 0;}ans=max(ans,dist[s]);}
 cout<<ans<<endl;return 0;}
