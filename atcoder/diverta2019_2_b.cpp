#include <cstdio>
#include <vector>
#include <set>
#include <algorithm>
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
 std::vector<long long> x(n), y(n);
 std::set<std::pair<long long,long long>> pts;
 for(int i=0;i<n;i++){ scanf("%lld %lld",&x[i],&y[i]); pts.insert({x[i],y[i]}); }
 int bestEdges=0;
 for(int i=0;i<n;i++) for(int j=0;j<n;j++){ if(i==j) continue;
  long long dx=x[j]-x[i], dy=y[j]-y[i];
  int edges=0;
  for(int k=0;k<n;k++){ if(pts.count({x[k]+dx, y[k]+dy})) edges++; }
  if(edges>bestEdges) bestEdges=edges;
 }
 int ans=n-bestEdges; if(ans<1) ans=1;
 printf("%d\n",ans); return 0;}
