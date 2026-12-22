#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;ll Y;if(scanf("%d %d %lld",&N,&M,&Y)!=3)return 0;vector<vector<pair<int,ll>>> adj(N+1);
 for(int i=0;i<M;i++){int u,v;ll t;scanf("%d %d %lld",&u,&v,&t);adj[u].push_back(make_pair(v,t));adj[v].push_back(make_pair(u,t));}
 vector<ll>X(N+1);for(int i=1;i<=N;i++)scanf("%lld",&X[i]);
 int H=N+1;ll INF=(ll)4e18;vector<vector<pair<int,ll>>> g=adj; // g has size N+1, careful
 vector<vector<pair<int,ll>>> gg(N+2);for(int i=1;i<=N;i++){gg[i]=adj[i];gg[i].push_back(make_pair(H,X[i]));gg[H].push_back(make_pair(i,X[i]+Y));}
 vector<ll> dist(N+2,INF);vector<char> vis(N+2,0);
 priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
 dist[1]=0;pq.push(make_pair(0LL,1));
 while(!pq.empty()){auto pr=pq.top();pq.pop();ll d=pr.first;int u=pr.second;if(d!=dist[u])continue;if(vis[u])continue;vis[u]=1;for(size_t k=0;k<gg[u].size();k++){int v=gg[u][k].first;ll w=gg[u][k].second;if(dist[v]>d+w){dist[v]=d+w;pq.push(make_pair(d+w,v));}}}
 string out;out.reserve((size_t)N*14);for(int k=2;k<=N;k++){out+=to_string(dist[k]);out+=(k==N?'\n':' ');}
 fputs(out.c_str(),stdout);return 0;}
