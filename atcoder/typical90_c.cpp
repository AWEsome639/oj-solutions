#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 vector<vector<int>>g(N+1);
 for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
 vector<int>d(N+1,-1);
 auto bfs=[&](int s){for(int i=1;i<=N;i++)d[i]=-1;d[s]=0;queue<int>q;q.push(s);int far=s;
  while(!q.empty()){int v=q.front();q.pop();if(d[v]>d[far])far=v;
   for(int u:g[v])if(d[u]==-1){d[u]=d[v]+1;q.push(u);}}
  return far;};
 int u=bfs(1);int v=bfs(u);
 printf("%d\n",d[v]+1);return 0;}
