#include <cstdio>
#include <vector>
#include <algorithm>
int main(){int n;scanf("%d",&n);std::vector<std::vector<int> > g(n);for(int i=0;i<n-1;i++){int a,b;scanf("%d%d",&a,&b);a--;b--;g[a].push_back(b);g[b].push_back(a);}for(int i=0;i<n;i++)std::sort(g[i].begin(),g[i].end());std::vector<int> it(n,0),out;std::vector<char> vis(n,0);std::vector<int> st;st.push_back(0);vis[0]=1;out.push_back(1);while(!st.empty()){int v=st.back();if(it[v]<(int)g[v].size()){int u=g[v][it[v]++];if(!vis[u]){vis[u]=1;out.push_back(u+1);st.push_back(u);}}else{st.pop_back();if(!st.empty())out.push_back(st.back()+1);}}for(size_t i=0;i<out.size();i++)printf("%d%c",out[i],i+1==out.size()?'\n':' ');return 0;}
