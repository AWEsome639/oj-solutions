#include <bits/stdc++.h>
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
std::vector<std::vector<int>> g(N+1);
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);}
std::vector<int> col(N+1,-1);bool ok=true;
for(int s=1;s<=N&&ok;s++){if(col[s]>=0)continue;col[s]=0;std::queue<int> q;q.push(s);
 while(!q.empty()){int v=q.front();q.pop();for(int u:g[v]){if(col[u]<0){col[u]=col[v]^1;q.push(u);}else if(col[u]==col[v]){ok=false;}}}}
printf(ok?"Yes\n":"No\n");return 0;}
