#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<vector<int>> rev(N+1);for(int i=0;i<M;i++){int x,y;scanf("%d %d",&x,&y);rev[y].push_back(x);}
 int Q;scanf("%d",&Q);vector<int> qt(Q+1),qv(Q+1);const int INF=1e9;vector<int> dist(N+1,INF);
 for(int i=1;i<=Q;i++){int t,v;scanf("%d %d",&t,&v);qt[i]=t;qv[i]=v;if(t==1&&i<dist[v])dist[v]=i;}
 priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
 for(int v=1;v<=N;v++)if(dist[v]<INF)pq.push(make_pair(dist[v],v));
 while(!pq.empty()){auto pr=pq.top();pq.pop();int d=pr.first,u=pr.second;if(d!=dist[u])continue;for(size_t k=0;k<rev[u].size();k++){int x=rev[u][k];if(d<dist[x]){dist[x]=d;pq.push(make_pair(d,x));}}}
 string out;for(int i=1;i<=Q;i++)if(qt[i]==2)out+=(dist[qv[i]]<=i?"Yes\n":"No\n");fputs(out.c_str(),stdout);return 0;}
