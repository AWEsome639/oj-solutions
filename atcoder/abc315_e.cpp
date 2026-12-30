#include <cstdio>
#include <vector>
using namespace std;
int n;vector<vector<int>> g;vector<char> vis;vector<int> res;
void dfs(int u){vis[u]=1;for(size_t k=0;k<g[u].size();k++){int v=g[u][k];if(!vis[v])dfs(v);}res.push_back(u);}
int main(){scanf("%d",&n);g.assign(n,vector<int>());
 for(int i=0;i<n;i++){int c,p;scanf("%d",&c);for(int j=0;j<c;j++){scanf("%d",&p);g[i].push_back(p-1);}}
 vis.assign(n,0);dfs(0);res.pop_back();
 for(int i=0;i<(int)res.size();i++)printf("%d%c",res[i]+1,i+1==(int)res.size()?'\n':' ');
 if(res.empty())printf("\n");return 0;}
