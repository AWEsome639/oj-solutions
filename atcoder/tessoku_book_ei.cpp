#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
vector<vector<int>>g(N+1);
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
vector<int>par(N+1,0);vector<char>vis(N+1,0);queue<int>q;vis[1]=1;q.push(1);
while(!q.empty()){int v=q.front();q.pop();if(v==N)break;for(int u:g[v])if(!vis[u]){vis[u]=1;par[u]=v;q.push(u);}}
vector<int>path;int v=N;while(v!=0){path.push_back(v);if(v==1)break;v=par[v];}
bool fst=true;for(int i=(int)path.size()-1;i>=0;i--){printf(fst?"%d":" %d",path[i]);fst=false;}printf("\n");return 0;}
