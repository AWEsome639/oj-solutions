#include <bits/stdc++.h>
using namespace std;
int par[200005];long long sz[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
vector<unordered_map<int,int>>mp;
int main(){int n,q;scanf("%d %d",&n,&q);
 mp.resize(n);for(int i=0;i<n;i++){int c;scanf("%d",&c);mp[i][c]=1;par[i]=i;sz[i]=1;}
 while(q--){int t,x,y;scanf("%d %d %d",&t,&x,&y);x--;
  if(t==1){y--;int a=find(x),b=find(y);if(a==b)continue;
   if(sz[a]<sz[b])swap(a,b);
   for(auto&kv:mp[b])mp[a][kv.first]+=kv.second;
   mp[b].clear();par[b]=a;sz[a]+=sz[b];}
  else{int a=find(x);auto it=mp[a].find(y);printf("%d\n",it==mp[a].end()?0:it->second);}}
 return 0;}
