#include <cstdio>
#include <vector>
#include <algorithm>
int par[200005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){ int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
 for(int i=1;i<=n;i++) par[i]=i;
 struct G{ long long c; std::vector<int> v; };
 std::vector<G> gs(m);
 for(int i=0;i<m;i++){ int k; long long c; scanf("%d %lld",&k,&c); gs[i].c=c; gs[i].v.resize(k);
  for(int j=0;j<k;j++) scanf("%d",&gs[i].v[j]); }
 std::sort(gs.begin(),gs.end(),[](const G&a,const G&b){return a.c<b.c;});
 long long total=0; int cnt=0;
 for(int i=0;i<m && cnt<n-1;i++){
  int base=find(gs[i].v[0]);
  for(size_t j=1;j<gs[i].v.size();j++){ int b=find(gs[i].v[j]); if(b!=base){ par[b]=base; total+=gs[i].c; cnt++; if(cnt==n-1) break; } }
 }
 if(cnt<n-1) printf("-1\n"); else printf("%lld\n",total);
 return 0;}
