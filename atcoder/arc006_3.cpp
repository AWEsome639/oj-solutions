#include <cstdio>
#include <vector>
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
 std::vector<int> piles;
 for(int i=0;i<n;i++){ int w; scanf("%d",&w);
  int best=-1; int bestv=1<<30;
  for(size_t j=0;j<piles.size();j++){ if(piles[j]>=w && piles[j]<bestv){ bestv=piles[j]; best=(int)j; } }
  if(best==-1) piles.push_back(w); else piles[best]=w;
 }
 printf("%d\n", (int)piles.size()); return 0;}
