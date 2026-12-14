#include <bits/stdc++.h>


#define ll long long

#define pii std::pair<int,int>

//#define DEBUG

const int N=1e5+5,Q=5e5+5,lgN=18;

using namespace std;

int premax,vis[N];

int n,q,op[Q],u[Q],v[Q];

struct Graph{
  int h[N],to[N<<1],nxt[N<<1],ecnt;
  int fa[N];
  int dfn[N],sz[N],cnt;
  inline void adde(int u,int v){nxt[++ecnt]=h[u];h[u]=ecnt;to[ecnt]=v;}
  inline void add(int u,int v){adde(u,v);adde(v,u);}
}T,C;

struct DSU{
  int f[N];
  inline void init(){
    for(int i=1;i<=n;i++)f[i]=i;
  }
  inline int find(int x){
    while(x^f[x])x=f[x]=f[f[x]];
    return x;
  }
  inline void merge(int x,int y){
    if((x=find(x))==(y=find(y)))return;
    C.add(x,y);
    f[x]=y;
  }
}U;

int mx[N<<1][lgN],lg[N<<1];

int dcnt,id[N];

set<int>s[N];

int top[N],mxs[N],cfa[N];

inline void dfsC(int u,int fa=0){
  C.dfn[u]=++C.cnt;
  C.sz[u]=1;
  mx[id[u]=++dcnt][0]=u;
  for(int i=C.h[u],v;i;i=C.nxt[i])if((v=C.to[i])^fa){
    cfa[v]=u;
    dfsC(v,u);
    if(C.sz[v]>C.sz[mxs[u]])mxs[u]=v;
    C.sz[u]+=C.sz[v];
    mx[++dcnt][0]=u;
  }
}

inline void dfs2(int u,int tp){
  top[u]=tp;
  if(mxs[u])dfs2(mxs[u],tp);
  for(int i=C.h[u],v;i;i=C.nxt[i])if((v=C.to[i])^cfa[u]&&v^mxs[u])
    dfs2(v,v);
}

std::vector<int>son[N];

inline int cmp(const int &x,const int &y){
  return T.dfn[x]<T.dfn[y];
}

inline void dfsT(int u,int fa=0){
  T.dfn[u]=++T.cnt;
  T.sz[u]=1;
  for(int i=T.h[u],v;i;i=T.nxt[i])if((v=T.to[i])^fa){
    T.fa[v]=u;
    dfsT(v,u);
    T.sz[u]+=T.sz[v];
    son[u].push_back(v);
  }
}

inline int lca(int x,int y){
  x=id[x];y=id[y];
  if(x>y)std::swap(x,y);
  int t=lg[y-x+1];
  return std::max(mx[x][t],mx[y-(1<<t)+1][t]);
}

inline void init(){
  U.init();
  for(int u=1;u<=n;u++){
    for(int i=T.h[u],v;i;i=T.nxt[i])if((v=T.to[i])<u){
      U.merge(v,u);
    }
  }
  for(int i=n;i;i--)if(!id[i])dfsC(i);
  for(int i=n;i;i--)if(!top[i])dfs2(i,i);
  for(int i=1;i<=n;i++)if(!T.dfn[i])dfsT(i);
  lg[0]=-1;
  for(int i=1;i<=dcnt;i++)lg[i]=lg[i>>1]+1;
  for(int j=1;(1<<j)<=dcnt;j++)
    for(int i=1;i+(1<<j)-1<=dcnt;i++)
      mx[i][j]=std::max(mx[i][j-1],mx[i+(1<<(j-1))][j-1]);
}

int ch[N][2],fa[N];

int w[N],sum[N];

#define lx ch[x][0]
#define rx ch[x][1]
#define chk(x) ((x)==ch[fa[x]][1])
#define isrt(x) (ch[fa[x]][0]!=x&&ch[fa[x]][1]!=x)

inline void pushup(int x){
  sum[x]=sum[lx]+w[x]+sum[rx];
}

inline void rotate(int x){
  int y=fa[x],z=fa[y],t=chk(x);
  fa[ch[x][!t]]=y;
  ch[y][t]=ch[x][!t];
  fa[x]=z;
  if(!isrt(y))ch[z][chk(y)]=x;
  ch[x][!t]=y;
  fa[y]=x;
  pushup(y);
  pushup(x);
}

inline void splay(int x){
  assert(x);
  for(int y=fa[x];!isrt(x);rotate(x),y=fa[x])if(!isrt(y))
    rotate(chk(x)^chk(y)?x:y);
}

inline int find_fir(int x){
  while(lx)x=lx;
  return x;
}

inline int find_one(int x,int prefer){
  if(!sum[x])assert(0);
  while(x){
    if(sum[ch[x][prefer]])x=ch[x][prefer];
    else if(w[x])return x;
    else x=ch[x][!prefer];
  }
  assert(0);
}

inline int find_pre(int x){
  splay(x);
  if(!lx)return fa[x];
  x=lx;
  while(rx)x=rx;
  return x;
}

inline void link(int x,int y,int flag=1){
  if(y)assert(x<y);
  splay(x);
  if(y)splay(y);
  w[x]=1;
  pushup(x);
  if(flag&&y){
    if(ch[y][1]){
      int tmp=find_fir(ch[y][1]);
      fa[ch[y][1]]=0;
      splay(tmp);
      ch[y][1]=0;
      if(!w[tmp]){
        link(tmp,find_pre(find_one(y,1)),0);
      }
    }
    ch[y][1]=x;
    pushup(y);
  }
  fa[x]=y;
}

inline int upper_floor(int x,int z){
  int ret=x;
  while(x){
    if(x<z){
      ret=x;
      x=lx;
    }else x=rx;
  }
  return ret;
}

inline pii query(int x,int z){
  if(x==z)return pii(0,x);
  pii ret;
  ret.second=x;
  int y=0;
  while(x){
    splay(x);
    if(rx){
      int w=rx;
      rx=0;
      w=find_fir(w);
      pushup(x);
      if(!::w[w]){
        splay(w);
        fa[w]=0;
        int tt=find_pre(find_one(x,1));
        link(w,tt,0);
      }
      splay(x);
    }
    rx=y;
    pushup(x);
    if(!(fa[x]&&fa[x]<z))break;
    y=x;
    x=fa[x];
  }
  splay(x);
  x=upper_floor(x,z);
  splay(x);
  ret.first=sum[rx]+1;
  if(sum[rx])
    ret.second=find_pre(find_one(rx,0));
  return ret;
}

inline bool in(int *dfn,int *sz,int x,int y){
  return dfn[y]<=dfn[x]&&dfn[x]<dfn[y]+sz[y];
}

inline int get_down(int x,int y){
  if(!in(T.dfn,T.sz,y,x))return T.fa[x];
  assert(x^y);
  int z=*--upper_bound(son[x].begin(),son[x].end(),y,cmp);
  return z;
}

inline bool check(int x,int y){
  if(x==y)return 1;
  int z=get_down(y,x);
  return in(C.dfn,C.sz,z,x);
}

inline int qry(int x,int y){
  int z=lca(x,y);
  pii a=query(x,z),b=query(y,z);
  return a.first+b.first+!(check(a.second,z)&&check(b.second,z));
}

inline int access(int x){
  int y=0;
  while(x){
    splay(x);
    if(rx){
      int w=rx;
      rx=0;
      pushup(x);
      w=find_fir(w);
      if(!::w[w]){
        splay(w);
        fa[w]=0;
        int tt=find_pre(find_one(x,1));
        link(w,tt,0);
      }
      splay(x);
    }
    rx=y;
    pushup(x);
    if(!fa[x]||sum[x])break;
    y=x;
    x=fa[x];
  }
  if(sum[x])
    return find_one(x,1);
  else return find_fir(x);
}

inline int getson(int x,int y){
  int ret=x;
  assert(x);
  while(top[x]^top[y]){
    if(s[top[x]].size())
      ret=*s[top[x]].rbegin();
    x=cfa[top[x]];
  }
  set<int>::iterator it=s[top[x]].lower_bound(y);
  if(it!=s[top[x]].begin()){
    ret=*--it;
  }
  return ret;
}

inline void add(int x,int y){
  if(x>y){
    link(y,x,0);
    C.fa[y]=x;
    s[top[y]].insert(y);
    return;
  }
  int z=getson(x,y);
  s[top[y]].insert(y);
  std::vector<int>v;
  int lstx=0;
  while(x){
    v.push_back(x);
    x=access(x);
    int z=find_pre(x);
    if(z>y){
      v.pop_back();
      break;
    }
    splay(x);
    lstx=x;
    fa[lx]=fa[x];
    w[x]=fa[x]=lx=0;
    pushup(x);
    x=C.fa[x];
  }
  for(int i=0,szv=v.size();i<szv-1;i++){
    splay(v[i]);
    splay(v[i+1]);
    assert(!ch[v[i+1]][1]);
    ch[v[i+1]][1]=v[i];
    fa[v[i]]=v[i+1];
    pushup(v[i+1]);
  }
  if(v.size())
    link(lstx,y,0);
  C.fa[y]=C.fa[z];
  C.fa[z]=y;
  if(!C.fa[y]){
    return;
  }
  splay(z);
  ch[y][0]=ch[z][0];
  if(ch[z][0])fa[ch[z][0]]=y;
  ch[z][0]=y;
  fa[y]=z;
  w[y]=w[z];
  w[z]=0;
  pushup(y);
  pushup(z);
}

int main(){
  scanf("%d%d",&n,&q);
  for(int i=1;i<=q;i++){
    scanf("%d%d%d",&op[i],&u[i],&v[i]);
    if(op[i]==1){
      T.add(u[i],v[i]);
    }
  }
  vis[1]=1;
  init();
  for(int i=1;i<=q;i++){
    if(op[i]==1){
      premax=max(premax,v[i]);
      vis[v[i]]=1;
      add(u[i],v[i]);
    }else
      printf("%d\n",qry(u[i],v[i]));
  }
  return 0;
}
