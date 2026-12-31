#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<vector<int>>ch(n);vector<int>par(n,-1);
 for(int i=1;i<n;i++){int p;scanf("%d",&p);p--;par[i]=p;ch[p].push_back(i);}
 vector<int>tin(n),dep(n,0),sz(n,1);int timer=0;
 vector<int>stk{0};vector<int>it(n,0);
 while(!stk.empty()){int u=stk.back();
  if(it[u]==0){tin[u]=timer++;}
  if(it[u]<(int)ch[u].size()){int v=ch[u][it[u]++];dep[v]=dep[u]+1;stk.push_back(v);}
  else stk.pop_back();}
 vector<int>ord(n);for(int i=0;i<n;i++)ord[tin[i]]=i;
 for(int i=n-1;i>0;i--){int u=ord[i];sz[par[u]]+=sz[u];}
 int maxd=0;for(int i=0;i<n;i++)maxd=max(maxd,dep[i]);
 vector<vector<int>>byD(maxd+1);
 for(int i=0;i<n;i++)byD[dep[i]].push_back(tin[i]);
 for(auto&v:byD)sort(v.begin(),v.end());
 int q;scanf("%d",&q);
 while(q--){int u,d;scanf("%d %d",&u,&d);u--;
  if(d>maxd){printf("0\n");continue;}
  auto&v=byD[d];
  int c=upper_bound(v.begin(),v.end(),tin[u]+sz[u]-1)-lower_bound(v.begin(),v.end(),tin[u]);
  printf("%d\n",c);}
 return 0;}
