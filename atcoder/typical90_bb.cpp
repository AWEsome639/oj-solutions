#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);
 vector<vector<int>> pap(N+1);
 vector<vector<int>> mem(M);
 for(int i=0;i<M;i++){int k;scanf("%d",&k);mem[i].resize(k);
  for(int j=0;j<k;j++){int r;scanf("%d",&r);mem[i][j]=r;pap[r].push_back(i);}}
 vector<int> dist(N+1,-1);
 dist[1]=0;queue<int> q;q.push(1);
 vector<char> used(M,0);
 while(!q.empty()){int v=q.front();q.pop();
  for(int p:pap[v]){ if(used[p])continue; used[p]=1;
    for(int u:mem[p]) if(dist[u]<0){dist[u]=dist[v]+1;q.push(u);} } }
 for(int i=1;i<=N;i++)printf("%d\n",dist[i]);
 return 0;}
