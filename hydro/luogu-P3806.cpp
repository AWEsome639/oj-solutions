#include <bits/stdc++.h>
using namespace std;
const int MAXN=10005;
vector<pair<int,int>> g[MAXN];
int n,m; int Kq[105]; bool ans[105];
bool removed_[MAXN]; int sz[MAXN];
vector<char> has;
vector<int> touched;
void calcSize(int u,int p){ sz[u]=1; for(auto&e:g[u]){int v=e.first; if(v!=p&&!removed_[v]){ calcSize(v,u); sz[u]+=sz[v]; } } }
int findCentroid(int u,int p,int tot){ for(auto&e:g[u]){int v=e.first; if(v!=p&&!removed_[v]&&sz[v]>tot/2) return findCentroid(v,u,tot);} return u; }
void collect(int u,int p,int d,int maxk, vector<int>&ds){ if(d>maxk) return; ds.push_back(d); for(auto&e:g[u]){int v=e.first; if(v!=p&&!removed_[v]) collect(v,u,d+e.second,maxk,ds);} }
void solve(int entry){
  calcSize(entry,0);
  int c=findCentroid(entry,0,sz[entry]);
  int maxk=0; for(int i=0;i<m;i++) maxk=max(maxk,Kq[i]);
  touched.clear(); has[0]=1; touched.push_back(0);
  for(auto&e:g[c]){ int v=e.first; if(removed_[v]) continue; vector<int> ds; collect(v,c,e.second,maxk,ds);
    for(int d:ds) for(int i=0;i<m;i++) if(!ans[i] && Kq[i]>=d && has[Kq[i]-d]) ans[i]=true;
    for(int d:ds) if(!has[d]){ has[d]=1; touched.push_back(d); }
  }
  for(int d:touched) has[d]=0;
  removed_[c]=true;
  for(auto&e:g[c]){ int v=e.first; if(!removed_[v]) solve(v); }
}
int main(){ scanf("%d %d",&n,&m); for(int i=0;i<n-1;i++){int u,v,w;scanf("%d %d %d",&u,&v,&w); g[u].push_back({v,w}); g[v].push_back({u,w});}
 int maxk=0; for(int i=0;i<m;i++){scanf("%d",&Kq[i]); maxk=max(maxk,Kq[i]);}
 has.assign(maxk+1,0);
 solve(1);
 for(int i=0;i<m;i++) printf("%s\n", ans[i]?"AYE":"NAY");
 return 0;
}
