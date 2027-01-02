#include <bits/stdc++.h>
using namespace std;
static int par[300005],rel_[300005],sz[300005];
static long long c0[300005],c1[300005];
static int bad[300005];
int find(int x){
  if(par[x]==x) return x;
  int p=par[x];
  int r=find(p);
  if(p!=r) rel_[x]^=rel_[p];
  par[x]=r;
  return r;
}
int main(){
  int N,Q; if(scanf("%d %d",&N,&Q)!=2) return 0;
  for(int i=1;i<=N;i++){par[i]=i;rel_[i]=0;sz[i]=1;c0[i]=1;c1[i]=0;bad[i]=0;}
  long long ans=0; int nbad=0;
  while(Q--){
    int u,v; scanf("%d %d",&u,&v);
    int ru=find(u), rv=find(v);
    int pu=rel_[u], pv=rel_[v];
    if(ru==rv){
      int d=pu^pv;
      if(d==0 && !bad[ru]){ ans-=min(c0[ru],c1[ru]); bad[ru]=1; nbad++; }
    } else {
      ans -= (bad[ru]?0:min(c0[ru],c1[ru])) + (bad[rv]?0:min(c0[rv],c1[rv]));
      int d=pu^pv^1;
      if(sz[ru]<sz[rv]){ int t=ru; ru=rv; rv=t; }
      par[rv]=ru; rel_[rv]=d; sz[ru]+=sz[rv];
      if(d==0){ c0[ru]+=c0[rv]; c1[ru]+=c1[rv]; }
      else { c0[ru]+=c1[rv]; c1[ru]+=c0[rv]; }
      if(bad[rv] && !bad[ru]){ bad[ru]=1; nbad++; }
      ans += bad[ru]?0:min(c0[ru],c1[ru]);
    }
    printf("%lld\n", nbad>0?-1:ans);
  }
  return 0;
}
