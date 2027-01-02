#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  vector<vector<int>> adj(N+1);
  for(int i=0;i<N-1;i++){int a,b;scanf("%d %d",&a,&b);adj[a].push_back(b);adj[b].push_back(a);}
  vector<int> par(N+1,0), ord; ord.reserve(N); ord.push_back(1); par[1]=0;
  for(size_t i=0;i<ord.size();i++){int v=ord[i];for(int u:adj[v])if(u!=par[v]){par[u]=v;ord.push_back(u);}}
  vector<int> down(N+1,1), up(N+1,1);
  for(int i=N-1;i>=0;i--){int v=ord[i];int s[3]={0,0,0};int c=0;
    for(int u:adj[v])if(u!=par[v]){int d=down[u];c++;
      if(d>s[0]){s[2]=s[1];s[1]=s[0];s[0]=d;}else if(d>s[1]){s[2]=s[1];s[1]=d;}else if(d>s[2])s[2]=d;}
    down[v]= (c>=3)? 1+s[0]+s[1]+s[2] : 1;}
  for(int oi=0;oi<N;oi++){int p=ord[oi];
    // arms: (value, id)  id = child id, -1 for up branch
    vector<pair<int,int>> arms; arms.reserve(adj[p].size());
    if(p!=1) arms.push_back({up[p],-1});
    for(int u:adj[p]) if(u!=par[p]) arms.push_back({down[u],u});
    sort(arms.begin(),arms.end(),[](const pair<int,int>&a,const pair<int,int>&b){return a.first>b.first;});
    int tot=(int)arms.size();
    for(int u:adj[p]) if(u!=par[p]){
      int cnt=tot-1, sum=0, used=0;
      for(int k=0;k<tot && used<3;k++){ if(arms[k].second==u) continue; sum+=arms[k].first; used++; }
      up[u] = (cnt>=3)? 1+sum : 1;
    }
  }
  int ans=0;
  for(int v=1;v<=N;v++){
    vector<int> arms;
    if(v!=1) arms.push_back(up[v]);
    for(int u:adj[v]) if(u!=par[v]) arms.push_back(down[u]);
    if((int)arms.size()>=4){ sort(arms.rbegin(),arms.rend()); int s=1+arms[0]+arms[1]+arms[2]+arms[3]; if(s>ans)ans=s; }
  }
  printf("%d\n",ans==0?-1:ans);
  return 0;
}
