#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<vector<pair<int,int>>> g(n+1);for(int i=0;i<n-1;i++){int u,v,w;scanf("%d %d %d",&u,&v,&w);g[u].push_back({v,w%2});g[v].push_back({u,w%2});}vector<int> col(n+1,-1);queue<int> q;col[1]=0;q.push(1);while(!q.empty()){int u=q.front();q.pop();for(auto&e:g[u])if(col[e.first]<0){col[e.first]=col[u]^e.second;q.push(e.first);}}for(int i=1;i<=n;i++)printf("%d\n",col[i]);}
