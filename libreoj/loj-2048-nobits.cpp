#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
static const int MAXN=50005, MAXM=100005;
int n,m;
struct Edge{int u,v,a,b;};
static Edge E[MAXM], EB[MAXM];
static int aRank[MAXM]; // rank in a-sorted order of the edge (rank of EB position?)
static Edge EA[MAXM];
struct Q{int u,v,a,b,id;};
static Q QS[50005];
static char ansv[50005];
// rollback DSU
static int par[MAXN], sz[MAXN], mxA[MAXN], mxB[MAXN];
struct Op{int x,y,oa,ob,osz;};
static Op hist[MAXM*4]; static int htop=0;
static inline int findp(int x){ while(par[x]!=x) x=par[x]; return x; }
static inline void uni(int u,int v,int aa,int bb){
    int ru=findp(u), rv=findp(v);
    if(ru==rv){
        int na=max(mxA[ru],aa), nb=max(mxB[ru],bb);
        if(na!=mxA[ru]||nb!=mxB[ru]){ hist[htop++]={ru,ru,mxA[ru],mxB[ru],sz[ru]}; mxA[ru]=na; mxB[ru]=nb; }
        return;
    }
    if(sz[ru]<sz[rv]) swap(ru,rv);
    hist[htop++]={ru,rv,mxA[ru],mxB[ru],sz[ru]};
    par[rv]=ru; sz[ru]+=sz[rv];
    mxA[ru]=max(mxA[ru],max(mxA[rv],aa));
    mxB[ru]=max(mxB[ru],max(mxB[rv],bb));
}
static inline void rollback(int to){
    while(htop>to){
        Op &o=hist[--htop];
        if(o.x==o.y){ mxA[o.x]=o.oa; mxB[o.x]=o.ob; }
        else { par[o.y]=o.y; sz[o.x]=o.osz; mxA[o.x]=o.oa; mxB[o.x]=o.ob; }
    }
}
static inline bool byb(const Edge&x,const Edge&y){ return x.b<y.b; }
static inline bool bya(const Edge&x,const Edge&y){ return x.a<y.a; }
static inline bool byaq(const Q&x,const Q&y){ return x.a<y.a; }
static inline bool bybq(const Q&x,const Q&y){ return x.b<y.b; }
int main(){
    if(scanf("%d %d",&n,&m)!=2) return 0;
    for(int i=0;i<m;i++){ scanf("%d %d %d %d",&E[i].u,&E[i].v,&E[i].a,&E[i].b); E[i].u--; E[i].v--; EA[i]=E[i]; EB[i]=E[i]; }
    int q; scanf("%d",&q);
    for(int i=0;i<q;i++){ scanf("%d %d %d %d",&QS[i].u,&QS[i].v,&QS[i].a,&QS[i].b); QS[i].u--; QS[i].v--; QS[i].id=i; }
    sort(EA,EA+m,bya);
    sort(EB,EB+m,byb);
    // aRank for EB entries: need to map edge -> its rank in a-order. Compute by sorting indices
    {
        vector<int> idx(m); for(int i=0;i<m;i++) idx[i]=i;
        sort(idx.begin(),idx.end(),[&](int x,int y){ return E[x].a<E[y].a; });
        // rank of EB entry: identify by (u,v,a,b) unique? use pointer matching via map of sorted copy
        // build a lookup: since EA is the sorted a-order, and EB is a permutation, map each EB entry to a rank via sorting a-order with an index tag
        // simpler: recompute ranks keyed by position in EB via sorting EB indices by a
        vector<int> idx2(m); for(int i=0;i<m;i++) idx2[i]=i;
        sort(idx2.begin(),idx2.end(),[&](int x,int y){ return EB[x].a<EB[y].a; });
        for(int r=0;r<m;r++) aRank[idx2[r]]=r;
    }
    sort(QS,QS+q,byaq);
    int B=320;
    int i=0;
    while(i<q){
        // find k for queries: group by block index g = k/B where k = #edges with a' <= query.a
        // groups are contiguous in a-order
        int g = -1, j=i;
        // determine g from the first query
        {
            int a0=QS[i].a;
            int k=(int)(upper_bound(EA,EA+m,a0,[](int val,const Edge&e){ return val<e.a; })-EA);
            g=k/B;
        }
        int permN=g*B;
        // collect all queries in this group (same g) — they are contiguous
        while(j<q){
            int k=(int)(upper_bound(EA,EA+m,QS[j].a,[](int val,const Edge&e){ return val<e.a; })-EA);
            if(k/B!=g) break;
            j++;
        }
        // sort queries [i,j) by b
        sort(QS+i,QS+j,bybq);
        // init DSU
        for(int t=0;t<n;t++){ par[t]=t; sz[t]=1; mxA[t]=-1; mxB[t]=-1; }
        htop=0;
        int ptr=0;
        for(int t=i;t<j;t++){
            Q &cur=QS[t];
            while(ptr<m && EB[ptr].b<=cur.b){
                if(aRank[ptr]<permN) uni(EB[ptr].u,EB[ptr].v,EB[ptr].a,EB[ptr].b);
                ptr++;
            }
            int k=(int)(upper_bound(EA,EA+m,cur.a,[](int val,const Edge&e){ return val<e.a; })-EA);
            int snap=htop;
            for(int r=permN;r<k;r++) if(EA[r].b<=cur.b) uni(EA[r].u,EA[r].v,EA[r].a,EA[r].b);
            bool ok=false;
            int ru=findp(cur.u), rv=findp(cur.v);
            if(cur.u==cur.v && cur.a==0 && cur.b==0) ok=true;
            else if(ru==rv && mxA[ru]==cur.a && mxB[ru]==cur.b) ok=true;
            ansv[cur.id]=ok?1:0;
            rollback(snap);
        }
        i=j;
    }
    string out; out.reserve(q*4);
    for(int t=0;t<q;t++) out += ansv[t]? "Yes\n":"No\n";
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
