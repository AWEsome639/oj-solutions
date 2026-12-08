#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
static const int MAXN=18, MAXM=130;
int n,m,k;
int eu[MAXM], ev[MAXM];
struct Con { int s,t,c; };
vector<Con> cons;
int par[MAXN];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
void uni(int a,int b){ a=find(a); b=find(b); if(a!=b) par[a]=b; }

int head[MAXN], nxt[2*MAXM], to[2*MAXM], eid[2*MAXM], ecnt;
int dfn[MAXN], low[MAXN], timer_;
bool isbr[MAXM];
void addEdge(int a,int b,int id){
  nxt[ecnt]=head[a]; to[ecnt]=b; eid[ecnt]=id; head[a]=ecnt++;
}
void dfs(int u,int pe){
  dfn[u]=low[u]=++timer_;
  for(int e=head[u]; e!=-1; e=nxt[e]){
    int v=to[e];
    if(eid[e]==pe) continue;
    if(!dfn[v]){ dfs(v,eid[e]); low[u]=min(low[u],low[v]); if(low[v]>dfn[u]) isbr[eid[e]]=true; }
    else low[u]=min(low[u],dfn[v]);
  }
}
int main(){
  if(scanf("%d %d %d",&n,&m,&k)!=3) return 0;
  for(int i=0;i<m;i++){ scanf("%d %d",&eu[i],&ev[i]); eu[i]--; ev[i]--; }
  for(int i=0;i<k;i++){ Con c; scanf("%d %d %d",&c.s,&c.t,&c.c); c.s--; c.t--; cons.push_back(c); }
  bool needBridge=false;
  for(auto&c:cons) if(c.c==2) needBridge=true;
  // fast reject sets
  vector<pair<int,int>> needConn; // all pairs needing connectivity
  for(auto&c:cons) if(c.s!=c.t) needConn.push_back({c.s,c.t});
  long long LIMIT=22;
  if(m>LIMIT){
    // cannot solve exactly within brute force; signal hard failure
    fprintf(stderr,"REFUSE: m=%d exceeds exact-enumeration limit %lld (n=%d)\n",m,LIMIT,n);
    abort();
  }
  long long ans=0;
  long long total=1LL<<m;
  for(long long mask=0; mask<total; mask++){
    for(int i=0;i<n;i++) par[i]=i;
    for(int i=0;i<m;i++) if(mask>>i&1) uni(eu[i],ev[i]);
    bool ok=true;
    for(auto&p:needConn) if(find(p.first)!=find(p.second)){ ok=false; break; }
    if(!ok) continue;
    if(needBridge){
      ecnt=0; for(int i=0;i<n;i++){ head[i]=-1; dfn[i]=0; }
      for(int i=0;i<m;i++){ isbr[i]=false; if(mask>>i&1){ addEdge(eu[i],ev[i],i); addEdge(ev[i],eu[i],i);} }
      timer_=0;
      for(int i=0;i<n;i++) if(!dfn[i]) dfs(i,-1);
      // cyclic vertex: has an incident non-bridge edge
      bool cyc[MAXN]={false};
      for(int i=0;i<m;i++) if((mask>>i&1) && !isbr[i]){ cyc[eu[i]]=true; cyc[ev[i]]=true; }
      // F' : bridge edges with both endpoints non-cyclic
      for(int i=0;i<n;i++) par[i]=i;
      for(int i=0;i<m;i++) if((mask>>i&1) && isbr[i] && !cyc[eu[i]] && !cyc[ev[i]]) uni(eu[i],ev[i]);
      for(auto&c:cons){
        if(c.c!=2) continue;
        if(c.s==c.t){ if(!cyc[c.s]) { ok=false; break; } }
        else { if(find(c.s)==find(c.t)) { ok=false; break; } } // bridge-only path => exactly 1 trail
      }
      if(!ok) continue;
    }
    ans++;
  }
  printf("%lld\n", ans%998244353LL);
  return 0;
}
