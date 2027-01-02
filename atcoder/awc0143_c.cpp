#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m;scanf("%d %d",&n,&m);vector<int> col(n+1);
for(int i=1;i<=n;i++)scanf("%d",&col[i]);
vector<vector<int>> adj(n+1);
for(int i=0;i<m;i++){int u,v;scanf("%d %d",&u,&v);adj[u].push_back(v);}
vector<char> vis(n+1,0);vis[1]=1;
vector<int> st;vector<int> ptr(n+1,0);st.push_back(1);
while(!st.empty()){
int cur=st.back();
if(ptr[cur]>=(int)adj[cur].size()){st.pop_back();continue;}
int nxt=adj[cur][ptr[cur]++];
if(vis[nxt])continue;
if(col[nxt]==col[cur])continue;
vis[nxt]=1;st.push_back(nxt);
}
vector<int> res;for(int i=1;i<=n;i++)if(!vis[i])res.push_back(i);
if(res.empty())printf("COMPLETE\n");
else{for(size_t i=0;i<res.size();i++)printf("%d%c",res[i],i+1==res.size()?'\n':' ');}
return 0;}
