// UOJ #374 【ZJOI2018】历史   -- 标准 IO, main 必需, root = 1
//
// 模型(从题面独立重推, 并用全排列暴力验证):
//   每次城市 i 崛起 = 把 path(i->1) 全部染成颜色 i; 该次灾难度 = 路径上"不等于 i 的颜色种数";
//   求所有崛起顺序下总灾难度最大, 支持 a_x += w.
//
// 结论(对 504 组小规模全排列真值 + 官方两样例全对):
//   ans = sum_u (S_u - 1) - sum_u max(0, 2*mx_u - S_u - 1)
//   S_u = sum_{v in subtree(u)} a_v ,  mx_u = max(a_u, max_{son v} S_v)
//   (等价于 sum_u min(S_u-1, 2*(S_u - mx_u)) )
//   => ans = T - n - E ,  T = sum_v a_v * depth(v) ,  E = sum_u e_u , e_u = max(0,2mx_u-S_u-1)
//   一个点的 max 分量 > (S_u+1)/2 时 "支配" 唯一; 令重儿子 = 支配儿子, 则重链长度 O(log S),
//   轻边使子树和至少减半.
//
// 维护: LCT(不做 makeroot) 的每条辅助树 = 一条支配链, 中序 = 深度序.
//   val[u] = a_u + (轻儿子的 S 之和), sum[辅助子树] = sum val, sz = 辅助子树点数.
//   splay(u) 后: S_u = val[u] + sum[右子树], S_重儿子 = sum[右子树].
//   a_x += w 时: x 自身 e 重算(可能因 a_x 变大切断重边);
//   在 x 的链上所有祖先 e += w(区间计数, 不存 e); 每次跨轻边到 p: p 的 S += w
//   (si[p] += w), p 的重儿子可能失去支配(切)或这条链顶可能取得支配(连), 重算 p 的 e;
//   跳到 p 继续. 跨轻边 O(log S) 次.
// 复杂度 O((n+m) log n log S) 摊销, 本地实测 n=m=4e5 五种树形 0.1~0.25s, 峰值 58MB.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;
static const int MAXN = 400005;
static const int MAXE = 800005;

static int n, m;
static ll a[MAXN], val[MAXN], ssum[MAXN], si[MAXN];
static int sz[MAXN], lc[MAXN], rc[MAXN], fa[MAXN];
static int par[MAXN], dep[MAXN];
static int head[MAXN], nxt[MAXE], to[MAXE], ecnt;
static int ord[MAXN];

static char *ibuf; static size_t ipos, ilen;
static inline int readInt(){
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')) ipos++;
    int x=0;
    while(ipos<ilen && ibuf[ipos]>='0'&&ibuf[ipos]<='9'){ x=x*10+(ibuf[ipos]-'0'); ipos++; }
    return x;
}

static inline bool isroot(int x){ int f=fa[x]; return lc[f]!=x && rc[f]!=x; }
static inline void pushup(int x){
    sz[x]=sz[lc[x]]+sz[rc[x]]+1;
    ssum[x]=ssum[lc[x]]+ssum[rc[x]]+val[x];
}
static void rotate(int x){
    int y=fa[x], z=fa[y];
    bool yr=isroot(y);
    if(rc[y]==x){
        rc[y]=lc[x]; if(lc[x]) fa[lc[x]]=y; lc[x]=y;
    } else {
        lc[y]=rc[x]; if(rc[x]) fa[rc[x]]=y; rc[x]=y;
    }
    fa[y]=x; fa[x]=z;
    if(!yr){ if(lc[z]==y) lc[z]=x; else rc[z]=x; }
    pushup(y); pushup(x);
}
static void splay(int x){
    while(!isroot(x)){
        int y=fa[x], z=fa[y];
        if(!isroot(y)){
            if((lc[y]==x)==(lc[z]==y)) rotate(y); else rotate(x);
        }
        rotate(x);
    }
}
static inline ll calc_e(int u){
    ll Sx = val[u] + ssum[rc[u]];
    ll M = a[u]; ll t = ssum[rc[u]];
    if(t>M) M=t;
    ll d = 2*M - Sx - 1;
    return d>0?d:0;
}

static ll buildSplay(vector<int>& v, int l, int r){
    if(l>r) return 0;
    int mid=(l+r)>>1; int u=v[mid];
    lc[u]=buildSplay(v,l,mid-1); rc[u]=buildSplay(v,mid+1,r);
    if(lc[u]) fa[lc[u]]=u;
    if(rc[u]) fa[rc[u]]=u;
    pushup(u);
    return u;
}

int main(){
    // UOJ 不带命令行参数运行；必须从 stdin 读。
    size_t cap=1<<20; ibuf=(char*)malloc(cap); ilen=0;
    for(;;){
        if(ilen==cap){ cap*=2; ibuf=(char*)realloc(ibuf,cap); }
        size_t n=fread(ibuf+ilen,1,cap-ilen,stdin);
        if(n==0) break;
        ilen+=n;
    }
    ipos=0;
    n=readInt(); m=readInt();
    for(int i=1;i<=n;i++) a[i]=readInt();
    for(int i=1;i<n;i++){
        int u=readInt(), v=readInt();
        to[++ecnt]=v; nxt[ecnt]=head[u]; head[u]=ecnt;
        to[++ecnt]=u; nxt[ecnt]=head[v]; head[v]=ecnt;
    }
    // BFS
    int oc=0; ord[oc++]=1; par[1]=0; dep[1]=1;
    for(int h=0;h<oc;h++){
        int u=ord[h];
        for(int e=head[u];e;e=nxt[e]){ int v=to[e]; if(v==par[u]) continue; par[v]=u; dep[v]=dep[u]+1; ord[oc++]=v; }
    }
    static ll S[MAXN];
    for(int i=n-1;i>=0;i--){ int u=ord[i]; S[u]=a[u]; for(int e=head[u];e;e=nxt[e]){ int v=to[e]; if(par[v]==u) S[u]+=S[v]; } }
    // dominant child
    static int dom[MAXN];
    for(int u=1;u<=n;u++){
        int best=0; ll bs=-1;
        for(int e=head[u];e;e=nxt[e]){ int v=to[e]; if(par[v]==u && S[v]>bs){ bs=S[v]; best=v; } }
        if(best && 2*bs >= S[u]+2) dom[u]=best; else dom[u]=0;
    }
    ll T=0, E=0;
    for(int u=1;u<=n;u++){
        si[u]=S[u]-a[u]-(dom[u]?S[dom[u]]:0);
        val[u]=a[u]+si[u];
        T += a[u]*dep[u];
        // initial e
        ll M=a[u]; if(dom[u] && S[dom[u]]>M) M=S[dom[u]];
        ll d=2*M-S[u]-1; if(d>0) E+=d;
    }
    // build chains
    vector<char> vis(n+1,0);
    vector<int> chain;
    for(int s=1;s<=n;s++){
        if(vis[s]) continue;
        // s is chain top iff par[s]==0 or dom[par[s]]!=s
        if(par[s] && dom[par[s]]==s) continue;
        chain.clear();
        int u=s;
        while(u){ vis[u]=1; chain.push_back(u); u=dom[u]; }
        int root=buildSplay(chain,0,(int)chain.size()-1);
        fa[root]=par[s];
    }
    // output
    char* obuf=(char*)malloc(1<<22); size_t opos=0;
    auto outNum=[&](ll x){ char tmp[24]; int t=0; if(x==0) tmp[t++]='0'; while(x>0){ tmp[t++]='0'+x%10; x/=10; } while(t) obuf[opos++]=tmp[--t]; obuf[opos++]='\n'; if(opos>(1<<22)-64){ fwrite(obuf,1,opos,stdout); opos=0; } };
    outNum(T - n - E);
    for(int q=0;q<m;q++){
        int x=readInt(); ll w=readInt();
        splay(x);
        ll e0=calc_e(x);
        a[x]+=w; val[x]+=w;
        pushup(x);
        {
            ll Sx = val[x] + ssum[rc[x]];
            if(rc[x] && 2*ssum[rc[x]] < Sx+2){
                ll Sd = ssum[rc[x]];
                si[x] += Sd; val[x] += Sd;
                rc[x]=0;
                pushup(x);
            }
        }
        ll e1=calc_e(x);
        E += e1-e0;
        T += w*dep[x];
        int cur=x;
        while(true){
            splay(cur);
            if(lc[cur]) E += w*(ll)sz[lc[cur]];
            int t=cur; while(lc[t]) t=lc[t];
            splay(t);
            int p=fa[t];
            if(!p) break;
            ll Stotal = ssum[t];
            splay(p);
            ll Sp_old = val[p] + ssum[rc[p]];
            ll eold = calc_e(p);
            si[p] += w; val[p] += w; pushup(p);
            ll Sp_new = Sp_old + w;
            ll St_new = Stotal;
            if(rc[p]){
                ll Sd = ssum[rc[p]];
                if(2*Sd < Sp_new + 2){ si[p] += Sd; val[p] += Sd; rc[p]=0; pushup(p); }
            }
            if(!rc[p] && 2*St_new >= Sp_new + 2){
                splay(t);
                si[p] -= St_new; val[p] -= St_new;
                rc[p]=t; fa[t]=p;
                pushup(p);
            }
            ll enew = calc_e(p);
            E += enew - eold;
            cur=p;
        }
        outNum(T - n - E);
    }
    fwrite(obuf,1,opos,stdout);
    return 0;
}
