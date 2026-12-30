#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;
static int par[10005];
static int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
static void uni(int a,int b){ a=find(a); b=find(b); if(a!=b) par[a]=b; }
static vector<int> gr[40005], rg[40005];
static int order_[40005]; static int ocnt;
static bool vis[40005];
static int comp_[40005];
static void dfs1(int s){
  int stack_[40005*2]; int top=0; stack_[top++]=s; vis[s]=true;
  // iterative with two-phase
  int st[40005], it[40005], tp=0;
  st[tp]=s; it[tp]=0; tp++;
  while(tp>0){
    int v=st[tp-1], &i=it[tp-1];
    if(i<(int)gr[v].size()){ int u=gr[v][i++]; if(!vis[u]){ vis[u]=true; st[tp]=u; it[tp]=0; tp++; } }
    else { order_[ocnt++]=v; tp--; }
  }
}
static void dfs2(int s,int c){
  int st[40005]; int tp=0; st[tp++]=s; comp_[s]=c;
  while(tp>0){ int v=st[--tp]; if(comp_[v]==-1) comp_[v]=c;
    for(size_t i=0;i<rg[v].size();i++){ int u=rg[v][i]; if(comp_[u]==-1){ comp_[u]=c; st[tp++]=u; } } }
}
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  for(int tc=1;tc<=T;tc++){
    int N,M; scanf("%d %d",&N,&M);
    vector<int> B(N);
    for(int i=0;i<N;i++) scanf("%d",&B[i]);
    vector<int> fob(N);
    for(int i=0;i<N;i++) fob[i]=(B[i]-1+2)%3;
    for(int i=0;i<N;i++) par[i]=i;
    vector<pair<int,int> > dif;
    bool dead=false;
    for(int q=0;q<M;q++){
      int A,Bb,K; scanf("%d %d %d",&A,&Bb,&K); A--; Bb--;
      if(K==0) uni(A,Bb);
      else dif.push_back(make_pair(A,Bb));
    }
    // comps
    vector<int> cid(N,-1); int nc=0;
    for(int i=0;i<N;i++){ int r=find(i); if(cid[r]<0) cid[r]=nc++; }
    vector<int> mask(nc,7);  // allowed bitmask
    for(int i=0;i<N;i++){ int c=cid[find(i)]; mask[c] &= (7 & ~(1<<fob[i])); }
    for(int c=0;c<nc;c++) if(mask[c]==0) dead=true;
    if(!dead){
      // adjacency of diff edges on comps
      vector<vector<int> > adj(nc);
      for(size_t i=0;i<dif.size();i++){
        int u=cid[find(dif[i].first)], v=cid[find(dif[i].second)];
        if(u==v){ dead=true; break; }
        adj[u].push_back(v); adj[v].push_back(u);
      }
      if(!dead){
        // fixed values
        vector<int> val(nc,-1);
        for(int c=0;c<nc;c++){ int m=mask[c]; if(__builtin_popcount(m)==1){ for(int b=0;b<3;b++) if(m>>b&1) val[c]=b; } }
        // propagate
        vector<int> q; for(int c=0;c<nc;c++) if(val[c]>=0) q.push_back(c);
        for(size_t qi=0;qi<q.size()&&!dead;qi++){
          int u=q[qi];
          for(size_t j=0;j<adj[u].size();j++){
            int v=adj[u][j];
            if(val[v]==-1){
              int m=mask[v];
              if((m>>val[u])&1) m &= ~(1<<val[u]);
              if(__builtin_popcount(m)==1){ int nv=-1; for(int b=0;b<3;b++) if(m>>b&1) nv=b; val[v]=nv; q.push_back(v); }
            } else if(val[v]==val[u]){ dead=true; break; }
          }
        }
        if(!dead){
          // 2-SAT on unfixed
          vector<int> var(nc,-1); int nv2=0;
          vector<int> lo(nc), hi(nc);
          for(int c=0;c<nc;c++) if(val[c]==-1){
            var[c]=nv2++; int a=-1,b=-1;
            for(int t=0;t<3;t++) if(mask[c]>>t&1){ if(a<0) a=t; else b=t; }
            lo[c]=a; hi[c]=b;
          }
          int tot=2*nv2;
          for(int i=0;i<tot;i++){ gr[i].clear(); rg[i].clear(); }
          for(int u=0;u<nc;u++) for(size_t j=0;j<adj[u].size();j++){
            int v=adj[u][j];
            if(u>v) continue;
            if(val[u]!=-1||val[v]!=-1) continue;
            // for each equal pair, clause u!=a OR v!=b
            for(int su=0;su<2;su++) for(int sv=0;sv<2;sv++){
              int au = su? hi[u]:lo[u];
              int bv = sv? hi[v]:lo[v];
              if(au!=bv) continue;
              // literal "u takes the other value of au": if au==lo -> u must be hi -> x=false
              int lu = (au==lo[u]) ? 2*var[u]+1 : 2*var[u];
              int lv = (bv==lo[v]) ? 2*var[v]+1 : 2*var[v];
              // clause lu OR lv
              gr[lu^1].push_back(lv); rg[lv].push_back(lu^1);
              gr[lv^1].push_back(lu); rg[lu].push_back(lv^1);
            }
          }
          memset(vis,0,sizeof(bool)*tot); ocnt=0;
          for(int i=0;i<tot;i++) if(!vis[i]) dfs1(i);
          for(int i=0;i<tot;i++) comp_[i]=-1;
          int cc=0;
          for(int i=tot-1;i>=0;i--){ int v=order_[i]; if(comp_[v]==-1) dfs2(v,cc++); }
          for(int i=0;i<tot;i+=2) if(comp_[i]==comp_[i+1]) dead=true;
        }
      }
    }
    printf("Case #%d: %s\n", tc, dead? "no":"yes");
  }
  return 0;
}
