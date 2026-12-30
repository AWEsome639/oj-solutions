#include <cstdio>
#include <cstring>
#define MAXN 100005
static int hd[MAXN], nxt[2*MAXN], to[2*MAXN], ec=0;
static int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN], cord[MAXN], pos[MAXN], curpos=0;
static int N;
static inline void addEdge(int u,int v){ to[ec]=v; nxt[ec]=hd[u]; hd[u]=ec++; }
static int SZ; static int mnv[2*262144], mxv[2*262144];
static char buf[1<<22]; static int bl=0, bp=0;
static inline int rd(){ while(bp<bl && (buf[bp]<'0'||buf[bp]>'9') && buf[bp]!='-') bp++;
 if(bp>=bl) return -1; int s=1; if(buf[bp]=='-'){s=-1;bp++;}
 int x=0; while(bp<bl && buf[bp]>='0'&&buf[bp]<='9'){ x=x*10+(buf[bp]-'0'); bp++; } return s*x; }
int main(){ bl=(int)fread(buf,1,sizeof(buf),stdin);
 N=rd(); if(N<0) return 0;
 for(int i=0;i<N;i++){ hd[i]=-1; heavy[i]=-1; }
 for(int i=0;i<N-1;i++){ int u=rd(), v=rd(); addEdge(u,v); addEdge(v,u); }
 static int order[MAXN], qq[MAXN]; int qh=0, qt=0; order[qt++]=0; par[0]=-1; dep[0]=0;
 static char vis[MAXN]; vis[0]=1;
 while(qh<qt){ int u=order[qh++]; for(int e=hd[u]; e!=-1; e=nxt[e]){ int v=to[e]; if(!vis[v]){ vis[v]=1; par[v]=u; dep[v]=dep[u]+1; order[qt++]=v; } } }
 for(int i=N-1;i>=0;i--){ int u=order[i]; sz[u]=1; int best=-1,bs=0;
  for(int e=hd[u]; e!=-1; e=nxt[e]){ int v=to[e]; if(v==par[u]) continue; sz[u]+=sz[v]; if(sz[v]>bs){ bs=sz[v]; best=v; } }
  heavy[u]=best; }
 int sp=0; qq[sp++]=0;
 while(sp>0){ int v=qq[--sp]; int u=v;
  while(u!=-1){ cord[u]=v; pos[u]=curpos++;
   for(int e=hd[u]; e!=-1; e=nxt[e]){ int w=to[e]; if(w==par[u]) continue; if(w!=heavy[u]) qq[sp++]=w; }
   u=heavy[u]; } }
 SZ=1; while(SZ<N) SZ<<=1;
 for(int i=0;i<2*SZ;i++){ mnv[i]=1000000; mxv[i]=-1; }
 for(int i=0;i<N;i++){ mnv[SZ+i]=0; mxv[SZ+i]=0; }
 for(int p=SZ-1;p>=1;p--){ int l=p<<1, r=l|1; mnv[p]=mnv[l]<mnv[r]?mnv[l]:mnv[r]; mxv[p]=mxv[l]>mxv[r]?mxv[l]:mxv[r]; }
 int Q=rd(); if(Q<0) return 0;
 static char obuf[1<<21]; int ol=0;
 while(Q--){ int x=rd(), a=rd(), b=rd();
  if(x==1){ int p=SZ+pos[a]; mnv[p]=mxv[p]=b;
   for(p>>=1; p>=1; p>>=1){ int l=p<<1, r=l|1;
    mnv[p]=mnv[l]<mnv[r]?mnv[l]:mnv[r]; mxv[p]=mxv[l]>mxv[r]?mxv[l]:mxv[r]; if(p==1) break; } }
  else { int lo=1000000, hi=-1; int u=a, v=b;
   while(cord[u]!=cord[v]){
    int s,e;
    if(dep[cord[u]]>=dep[cord[v]]){ s=pos[cord[u]]; e=pos[u]; u=par[cord[u]]; }
    else { s=pos[cord[v]]; e=pos[v]; v=par[cord[v]]; }
    for(s+=SZ, e+=SZ+1; s<e; s>>=1, e>>=1){
     if(s&1){ if(mnv[s]<lo) lo=mnv[s]; if(mxv[s]>hi) hi=mxv[s]; s++; }
     if(e&1){ e--; if(mnv[e]<lo) lo=mnv[e]; if(mxv[e]>hi) hi=mxv[e]; } }
   }
   { int s,e; if(dep[u]<=dep[v]){ s=pos[u]; e=pos[v]; } else { s=pos[v]; e=pos[u]; }
    for(s+=SZ, e+=SZ+1; s<e; s>>=1, e>>=1){
     if(s&1){ if(mnv[s]<lo) lo=mnv[s]; if(mxv[s]>hi) hi=mxv[s]; s++; }
     if(e&1){ e--; if(mnv[e]<lo) lo=mnv[e]; if(mxv[e]>hi) hi=mxv[e]; } } }
   if(lo>0 && lo==hi){ obuf[ol++]='Y'; obuf[ol++]='E'; obuf[ol++]='S'; }
   else { obuf[ol++]='N'; obuf[ol++]='O'; }
   obuf[ol++]='\n';
   if(ol > (1<<21)-16){ fwrite(obuf,1,ol,stdout); ol=0; }
  }
 }
 fwrite(obuf,1,ol,stdout);
 return 0;}
