#include <cstdio>
#include <vector>
#include <queue>
int main(){ int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
 std::vector<std::vector<int>> st(m); std::vector<int> pos(m,0);
 for(int i=0;i<m;i++){ int k; scanf("%d",&k); st[i].resize(k); for(int j=0;j<k;j++) scanf("%d",&st[i][j]); }
 std::vector<std::vector<int>> which(n+1);
 std::queue<int> qq;
 for(int i=0;i<m;i++){ int c=st[i][0]; which[c].push_back(i); if(which[c].size()==2) qq.push(c); }
 int removed=0, total=0; for(int i=0;i<m;i++) total+=st[i].size();
 while(!qq.empty()){ int c=qq.front(); qq.pop(); if(which[c].size()!=2) continue;
  int a=which[c][0], b=which[c][1]; which[c].clear();
  // pop a and b
  int arr[2]={a,b};
  for(int k=0;k<2;k++){ int ci=arr[k]; removed++; pos[ci]++;
   if(pos[ci] < (int)st[ci].size()){ int nc=st[ci][pos[ci]]; which[nc].push_back(ci); if(which[nc].size()==2) qq.push(nc); } }
 }
 if(removed==total) printf("Yes\n"); else printf("No\n");
 return 0;}
