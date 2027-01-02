#include <bits/stdc++.h>
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<std::vector<int>> g(N+1);
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
for(int k=1;k<=N;k++){std::sort(g[k].begin(),g[k].end());
 printf("%d: {",k);
 for(size_t i=0;i<g[k].size();i++)printf(i?", %d":"%d",g[k][i]);
 printf("}\n");}
return 0;}
