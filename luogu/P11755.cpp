#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int n,q;static vector<pair<int,int> > adj[100005];static int par[100005],dep[100005];
static int eu[100005],ev[100005];static int dsu[100005];static int ans[100005];static int edgeId[100005];
static int find(int x){while(dsu[x]!=x){dsu[x]=dsu[dsu[x]];x=dsu[x];}return x;}
static void dfs(int u,int p,int d){
 par[u]=p;dep[u]=d;
 for(size_t i=0;i<adj[u].size();i++){int v=adj[u][i].first,e=adj[u][i].second;if(v==p)continue;
  edgeId[v]=e;dfs(v,u,d+1);}}
int main(){scanf("%d %d",&n,&q);
 for(int i=1;i<n;i++){int u,v;scanf("%d %d",&u,&v);eu[i]=u;ev[i]=v;
  adj[u].push_back(make_pair(v,i));adj[v].push_back(make_pair(u,i));}
 dfs(1,0,0);
 for(int i=1;i<=n;i++)dsu[i]=i;
 vector<pair<int,int> > ops(q);for(int i=0;i<q;i++)scanf("%d %d",&ops[i].first,&ops[i].second);
 for(int i=q-1;i>=0;i--){int u=find(ops[i].first),v=find(ops[i].second);
  while(u!=v){
   if(dep[u]<dep[v])swap(u,v);
   ans[edgeId[u]]=i+1;
   dsu[u]=find(par[u]);
   u=find(u);}}
 for(int i=1;i<n;i++)printf("%d%c",ans[i],(i==n-1)?'\n':' ');}
