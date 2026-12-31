#include <cstdio>
#include <vector>
#include <queue>
#include <functional>
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
std::vector<std::vector<int>> g(n+1);std::vector<int> deg(n+1,0);
for(int i=0;i<m;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);deg[b]++;}
std::priority_queue<int,std::vector<int>,std::greater<int>> pq;
for(int i=1;i<=n;i++)if(deg[i]==0)pq.push(i);
std::vector<int> ans;
while(!pq.empty()){int x=pq.top();pq.pop();ans.push_back(x);
for(int y:g[x]){if(--deg[y]==0)pq.push(y);}}
if((int)ans.size()!=n){printf("-1\n");return 0;}
for(int i=0;i<n;i++)printf("%d%c",ans[i],i+1<n?' ':'\n');
return 0;}
