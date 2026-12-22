#include <bits/stdc++.h>
using namespace std;
int main(){int N;while(scanf("%d",&N)==1&&N){int M;scanf("%d",&M);vector<vector<int>> adj(N);for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);adj[v].push_back(u);}vector<int> col(N,-1);bool ok=true;for(int i=0;i<N&&ok;i++){if(col[i]!=-1)continue;col[i]=0;queue<int> q;q.push(i);while(!q.empty()&&ok){int u=q.front();q.pop();for(int v:adj[u]){if(col[v]==-1){col[v]=col[u]^1;q.push(v);}else if(col[v]==col[u]){ok=false;break;}}}}puts(ok?"BICOLORABLE":"NOT BICOLORABLE");}return 0;}
