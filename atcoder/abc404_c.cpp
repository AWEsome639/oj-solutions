#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<vector<int>> g(N+1);vector<int> deg(N+1,0);
 for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);g[a].push_back(b);g[b].push_back(a);deg[a]++;deg[b]++;}
 bool ok=(M==N);for(int i=1;i<=N;i++)if(deg[i]!=2)ok=false;
 if(ok){vector<int> vis(N+1,0);vector<int> st={1};vis[1]=1;int cnt=1;while(!st.empty()){int u=st.back();st.pop_back();for(int v:g[u])if(!vis[v]){vis[v]=1;cnt++;st.push_back(v);}}if(cnt!=N)ok=false;}
 printf("%s\n",ok?"Yes":"No");return 0;}
