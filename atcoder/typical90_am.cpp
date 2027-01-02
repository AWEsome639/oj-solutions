#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);
 vector<vector<int>> g(N+1);
 for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
 // iterative dfs to get order and parent
 vector<int> par(N+1,0),order;order.reserve(N);
 vector<char> vis(N+1,0);
 vector<int> st{1};vis[1]=1;
 while(!st.empty()){int v=st.back();st.pop_back();order.push_back(v);
  for(int to:g[v])if(!vis[to]){vis[to]=1;par[to]=v;st.push_back(to);}}
 vector<long long> sz(N+1,1);
 long long ans=0;
 for(int i=N-1;i>=0;i--){int v=order[i];if(par[v]){ans+=(long long)sz[v]*(N-sz[v]);sz[par[v]]+=sz[v];}}
 printf("%lld\n",ans);return 0;}
