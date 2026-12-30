#include <cstdio>
#include <vector>
#include <queue>
int main(){int n,q;scanf("%d%d",&n,&q);std::vector<std::vector<int> > g(n);for(int i=0;i<n-1;i++){int a,b;scanf("%d%d",&a,&b);a--;b--;g[a].push_back(b);g[b].push_back(a);}std::vector<int> d(n,-1);d[0]=0;std::queue<int> qu;qu.push(0);while(!qu.empty()){int v=qu.front();qu.pop();for(size_t i=0;i<g[v].size();i++){int u=g[v][i];if(d[u]<0){d[u]=d[v]+1;qu.push(u);}}}for(int i=0;i<q;i++){int c,dd;scanf("%d%d",&c,&dd);c--;dd--;printf("%s\n",((d[c]-d[dd])%2==0)?"Town":"Road");}return 0;}
