// P11389 [COCI 2024/2025 #1] 等级 / Hijerarhija
// n 个点、n-1 条父子有向边；每次把给定的一条父子关系反向；问每次操作前后是否是有根树。
// 判据：每个点入度 <= 1 且入度为 0 的点恰好 1 个（此时是森林，只有一个根即为树）
#include <bits/stdc++.h>
using namespace std;
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
  vector<int> indeg(n+1,0);
  set<pair<int,int>> edges;
  for(int i=0;i<n-1;i++){ int u,v; scanf("%d %d",&u,&v);
    edges.insert({u,v}); indeg[v]++; }
  auto cnt0=[&](){ int c=0; for(int i=1;i<=n;i++) if(indeg[i]==0) c++; return c; };
  auto isTree=[&](){
    int c0=0;
    for(int i=1;i<=n;i++){ if(indeg[i]>1) return false; if(indeg[i]==0) c0++; }
    return c0==1;
  };
  int m; if(scanf("%d",&m)!=1) return 0;
  printf(isTree()? "DA\n":"NE\n");
  while(m--){ int u,v; scanf("%d %d",&u,&v);
    // 找到当前方向，反向
    if(edges.count({u,v})){ edges.erase({u,v}); edges.insert({v,u}); indeg[v]--; indeg[u]++; }
    else { edges.erase({v,u}); edges.insert({u,v}); indeg[u]--; indeg[v]++; }
    printf(isTree()? "DA\n":"NE\n");
  }
  return 0; }
