#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;scanf("%d %d",&n,&m);vector<vector<int>>g(n);
 for(int i=0;i<m;i++){int u,v;scanf("%d %d",&u,&v);u--;v--;g[u].push_back(v);}
 int S,T;scanf("%d %d",&S,&T);S--;T--;
 vector<vector<int>>dist(n,vector<int>(3,-1));
 queue<pair<int,int>>q;dist[S][0]=0;q.push({S,0});
 while(!q.empty()){auto p=q.front();q.pop();int u=p.first,r=p.second;
  for(int v:g[u]){int nr=(r+1)%3;if(dist[v][nr]<0){dist[v][nr]=dist[u][r]+1;q.push({v,nr});}}}
 if(dist[T][0]<0)printf("-1\n");else printf("%d\n",dist[T][0]/3);
 return 0;}
