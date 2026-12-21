#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<vector<pair<int,int>>> g(N+1);
 for(int i=0;i<M;i++){int a,b,w;scanf("%d %d %d",&a,&b,&w);g[a].push_back(make_pair(b,w));}
 const int K=1024; vector<char> vis((size_t)(N+1)*K,0); queue<int> q; vis[(size_t)1*K+0]=1; q.push(1*K+0);
 while(!q.empty()){int s=q.front();q.pop();int v=s/K,x=s%K; for(size_t i=0;i<g[v].size();i++){int nv=g[v][i].first,nx=x^g[v][i].second; int ns=nv*K+nx; if(!vis[ns]){vis[ns]=1;q.push(ns);} }}
 for(int x=0;x<K;x++) if(vis[(size_t)N*K+x]){printf("%d\n",x);return 0;}
 printf("-1\n"); return 0;}
