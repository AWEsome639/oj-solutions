#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m,s,k;scanf("%d %d %d %d",&n,&m,&s,&k);
vector<vector<int>> g(n+1);
for(int i=0;i<m;i++){int u,v;scanf("%d %d",&u,&v);g[u].push_back(v);g[v].push_back(u);}
vector<int> dist(n+1,-1);queue<int> q;dist[s]=0;q.push(s);
while(!q.empty()){int u=q.front();q.pop();
if(dist[u]>=k)continue;
for(int v:g[u])if(dist[v]<0){dist[v]=dist[u]+1;q.push(v);} }
int cnt=0;for(int i=1;i<=n;i++)if(dist[i]>=0&&dist[i]<=k)cnt++;
printf("%d\n",cnt);return 0;}
