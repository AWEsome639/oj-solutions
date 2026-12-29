// SPOJ PANIC - Panic in the Plazas
// C++14, O((n+m) log n) per case, fast fread I/O, exact rational comparison via __int128.
#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
#include <utility>
#include <functional>
using namespace std;

static const int MAXN = 50005;
static const int MAXM = 250005;
static const long long INF = (long long)4e18;

static int head[MAXN], eto[2*MAXM], ew[2*MAXM], enext[2*MAXM], ecnt;
static int ru[MAXM], rv[MAXM], ra[MAXM], rb[MAXM];
static long long dist_[MAXN];
static int rp_head[MAXN], rp_to[2*MAXM], rp_next[2*MAXM], rpcnt;
static bool seed_[MAXN], vis[MAXN];
static int bq[MAXN];

// ---- fast input ----
static char ibuf[1<<20]; static int ilen=0, ipos=0;
static inline int gc(){ if(ipos==ilen){ ilen=(int)fread(ibuf,1,sizeof ibuf,stdin); ipos=0; if(ilen==0) return -1;} return (unsigned char)ibuf[ipos++]; }
static inline bool readInt(int &out){ int c=gc(); if(c==-1) return false; while(c!=-1 && (c<'0'||c>'9')) c=gc(); if(c==-1) return false; int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); } out=x; return true; }

// ---- fast output ----
static char obuf[1<<20]; static int opos=0;
static inline void flushOut(){ fwrite(obuf,1,opos,stdout); opos=0; }
static inline void pc(char c){ if(opos==(int)sizeof obuf) flushOut(); obuf[opos++]=c; }
static inline void writeInt(int x){ if(x==0){pc('0');return;} char s[12]; int l=0; while(x){s[l++]=(char)('0'+x%10); x/=10;} while(l) pc(s[--l]); }

static inline void addEdge(int u,int v,int w){ eto[ecnt]=v; ew[ecnt]=w; enext[ecnt]=head[u]; head[u]=ecnt++; }

// compare a/b vs c/d (positive denominators): >0 if a/b > c/d
static inline int cmpFrac(long long a,long long b,long long c,long long d){
    __int128 l=(__int128)a*d, r=(__int128)c*b;
    return (l>r)-(l<r);
}

int main(){
    int t; if(!readInt(t)) return 0;
    while(t--){
        int n,m,k; readInt(n); readInt(m); readInt(k);
        for(int i=1;i<=n;i++){ head[i]=-1; rp_head[i]=-1; dist_[i]=INF; seed_[i]=false; vis[i]=false; }
        ecnt=0; rpcnt=0;
        for(int i=0;i<m;i++){
            int u,v,a,b; readInt(u); readInt(v); readInt(a); readInt(b);
            ru[i]=u; rv[i]=v; ra[i]=a; rb[i]=b;
            addEdge(u,v,a); addEdge(v,u,b);
        }
        // multi-source Dijkstra
        priority_queue<pair<long long,int>, vector<pair<long long,int> >, greater<pair<long long,int> > > pq;
        for(int i=0;i<k;i++){ int s; readInt(s); if(dist_[s]!=0){ dist_[s]=0; pq.push(make_pair(0LL,s)); } }
        while(!pq.empty()){
            pair<long long,int> top=pq.top(); pq.pop();
            long long d=top.first; int u=top.second;
            if(d!=dist_[u]) continue;
            for(int e=head[u]; e!=-1; e=enext[e]){
                int v=eto[e]; long long nd=d+ew[e];
                if(nd<dist_[v]){ dist_[v]=nd; pq.push(make_pair(nd,v)); }
            }
        }
        // unreachable -> infinite survival
        bool anyInf=false;
        for(int i=1;i<=n;i++) if(dist_[i]==INF){ anyInf=true; break; }
        if(anyInf){
            bool first=true;
            for(int i=1;i<=n;i++) if(dist_[i]==INF){ if(!first) pc(' '); first=false; writeInt(i); }
            pc('\n');
            continue;
        }
        // global maximum M = max(max dist, max meeting time T)
        long long Dmax=0; for(int i=1;i<=n;i++) if(dist_[i]>Dmax) Dmax=dist_[i];
        long long Mnum=Dmax, Mden=1;
        for(int i=0;i<m;i++){
            int u=ru[i],v=rv[i]; long long a=ra[i],b=rb[i];
            long long num=a*b + dist_[u]*b + dist_[v]*a;
            long long den=a+b;
            if(cmpFrac(num,den,Mnum,Mden)>0){ Mnum=num; Mden=den; }
        }
        // seeds: plazas with dist==M, endpoints of roads with T==M; also build reverse propagation edges
        for(int i=1;i<=n;i++) if(cmpFrac(dist_[i],1,Mnum,Mden)==0) seed_[i]=true;
        for(int i=0;i<m;i++){
            int u=ru[i],v=rv[i]; long long a=ra[i],b=rb[i];
            long long num=a*b + dist_[u]*b + dist_[v]*a;
            long long den=a+b;
            if(cmpFrac(num,den,Mnum,Mden)==0){ seed_[u]=true; seed_[v]=true; }
            if(dist_[u]+a==dist_[v]){ rp_to[rpcnt]=u; rp_next[rpcnt]=rp_head[v]; rp_head[v]=rpcnt++; }
            if(dist_[v]+b==dist_[u]){ rp_to[rpcnt]=v; rp_next[rpcnt]=rp_head[u]; rp_head[u]=rpcnt++; }
        }
        // reverse BFS from seeds over propagation predecessors
        int qh=0,qt=0;
        for(int i=1;i<=n;i++) if(seed_[i] && !vis[i]){ vis[i]=true; bq[qt++]=i; }
        while(qh<qt){
            int u=bq[qh++];
            for(int e=rp_head[u]; e!=-1; e=rp_next[e]){
                int v=rp_to[e];
                if(!vis[v]){ vis[v]=true; bq[qt++]=v; }
            }
        }
        bool first=true;
        for(int i=1;i<=n;i++) if(vis[i]){ if(!first) pc(' '); first=false; writeInt(i); }
        pc('\n');
    }
    flushOut();
    return 0;
}