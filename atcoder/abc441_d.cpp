#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,M,L; ll S,T;
vector<vector<pair<int,int>>> adj;
vector<char> ok;
void dfs(int u,int k,ll cost){
  if(cost>T)return;
  if(k==L){if(cost>=S)ok[u]=1;return;}
  if(cost+(ll)(L-k)>T)return;
  for(size_t i=0;i<adj[u].size();i++)dfs(adj[u][i].first,k+1,cost+adj[u][i].second);
}
int main(){if(scanf("%d %d %d %lld %lld",&N,&M,&L,&S,&T)!=5)return 0;adj.assign(N+1,{});for(int i=0;i<M;i++){int u,v,c;scanf("%d %d %d",&u,&v,&c);adj[u].push_back(make_pair(v,c));}
 ok.assign(N+1,0);dfs(1,0,0);
 string out;bool first=true;for(int v=1;v<=N;v++)if(ok[v]){if(!first)out+=' ';out+=to_string(v);first=false;}
 out+='\n';fwrite(out.data(),1,out.size(),stdout);return 0;}
