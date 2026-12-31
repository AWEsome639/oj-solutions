#include <bits/stdc++.h>
using namespace std;
vector<int> g[200005];
int indeg[200005];
int main(){int N,M;scanf("%d %d",&N,&M);
for(int i=0;i<M;i++){int x,y;scanf("%d %d",&x,&y);g[x].push_back(y);indeg[y]++;}
deque<int> q;
for(int i=1;i<=N;i++)if(indeg[i]==0)q.push_back(i);
vector<int> ans(N+1,0);int t=0;bool uniq=true;
while(!q.empty()){if(q.size()>1)uniq=false;int v=q.front();q.pop_front();ans[v]=++t;
 for(int w:g[v])if(--indeg[w]==0)q.push_back(w);}
if(uniq&&t==N){printf("Yes\n");for(int i=1;i<=N;i++)printf(i==N?"%d\n":"%d ",ans[i]);}
else printf("No\n");
return 0;}
