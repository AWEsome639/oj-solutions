#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<vector<int>> adj(N+1);for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);adj[a].push_back(b);}
 vector<unsigned char> vis(N+1,0);vector<int> q;q.push_back(1);vis[1]=1;
 for(size_t h=0;h<q.size();h++){int u=q[h];for(size_t k=0;k<adj[u].size();k++){int v=adj[u][k];if(!vis[v]){vis[v]=1;q.push_back(v);}}}
 printf("%d\n",(int)q.size());return 0;}
