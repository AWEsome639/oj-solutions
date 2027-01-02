#include <bits/stdc++.h>
using namespace std;
int main(){int N,T;if(scanf("%d %d",&N,&T)!=2)return 0;
vector<vector<int>>g(N+1);
for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
vector<int>par(N+1,0),order;vector<char>vis(N+1,0);queue<int>q;vis[T]=1;q.push(T);
while(!q.empty()){int v=q.front();q.pop();order.push_back(v);for(int u:g[v])if(!vis[u]){vis[u]=1;par[u]=v;q.push(u);}}
vector<int>h(N+1,0);
for(int i=(int)order.size()-1;i>=0;i--){int v=order[i];if(par[v])h[par[v]]=max(h[par[v]],h[v]+1);}
for(int i=1;i<=N;i++)printf(i==1?"%d":" %d",h[i]);printf("\n");return 0;}
