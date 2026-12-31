#include <cstdio>
#include <vector>
int p[111];
int f(int x){return p[x]==x?x:p[x]=f(p[x]);}
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;for(int i=1;i<=N;i++)p[i]=i;
std::vector<int> ec(N+1,0);
for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);int a=f(u),b=f(v);if(a!=b)p[b]=a;ec[u]++;}
std::vector<int> edge(N+1,0);
for(int i=1;i<=N;i++){int r=f(i);edge[r]+=ec[i];}
std::vector<int> sz(N+1,0);for(int i=1;i<=N;i++)sz[f(i)]++;
int ans=0;for(int i=1;i<=N;i++)if(p[i]==i){if(edge[i]==sz[i]-1)ans++;}
printf("%d\n",ans);return 0;}