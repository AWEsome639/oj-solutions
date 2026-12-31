#include <cstdio>
#include <vector>
int N;std::vector<std::vector<int>> g;std::vector<int> col,cnt,good;
void dfs(int v,int p){cnt[col[v]]++;if(cnt[col[v]]==1)good[v]=1;for(int u:g[v])if(u!=p)dfs(u,v);cnt[col[v]]--;}
int main(){if(scanf("%d",&N)!=1)return 0;col.assign(N+1,0);for(int i=1;i<=N;i++)scanf("%d",&col[i]);
g.assign(N+1,{});for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
cnt.assign(100005,0);good.assign(N+1,0);dfs(1,0);
for(int i=1;i<=N;i++)if(good[i])printf("%d\n",i);return 0;}