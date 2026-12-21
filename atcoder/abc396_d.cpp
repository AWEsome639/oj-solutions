#include <bits/stdc++.h>
using namespace std;
int N,M; vector<vector<pair<int,unsigned long long>>> g; unsigned long long ans=ULLONG_MAX;
void dfs(int v,int mask,unsigned long long x){ if(v==N){ if(x<ans) ans=x; return; } for(auto&e:g[v]){ int to=e.first; if(!(mask>>to&1)) dfs(to, mask|(1<<to), x^e.second); } }
int main(){ scanf("%d %d",&N,&M); g.assign(N+1,{}); for(int i=0;i<M;i++){ int u,v; unsigned long long w; scanf("%d %d %llu",&u,&v,&w); g[u].push_back({v,w}); g[v].push_back({u,w}); } dfs(1, 1<<1, 0); printf("%llu\n", ans); return 0; }
