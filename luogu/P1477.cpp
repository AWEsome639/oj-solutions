// P1477 [NOI2008] 假面舞会
// 建模：信息 a→b 表示 class(b) = class(a)+1 (mod k)。建图时加 a→b 权 +1、b→a 权 -1。
// 对每个连通块 DFS 求相对层号 d[]；遇到已访问点则 |d[u]+w-d[v]| 是一个环长，k 必须是所有环长的因数。
//   · 有环：令 g = 所有环长的 gcd。最大类数 = g；最小类数 = g 的最小 ≥3 的因数（没有则无解）。
//   · 无环：每块取 span = max(d)-min(d)+1（各块可错开占不同层），最大类数 = Σspan；最小类数 = 3。
//   · 结果 < 3 则输出 -1 -1。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
using namespace std;
static const int MAXM=2000005;
static int head[100005], to[MAXM], nxt[MAXM], wt[MAXM], ecnt;
static int d[100005];
static char vis[100005];
static int stk[100005];
static inline void addEdge(int u,int v,int w){
    to[ecnt]=v; wt[ecnt]=w; nxt[ecnt]=head[u]; head[u]=ecnt++;
}
static int gcdInt(int a,int b){ while(b){ int t=a%b; a=b; b=t; } return a; }
// 快速读入
static char buf[1<<25];
static size_t blen=0, bpos=0;
static inline int readInt(){
    if(bpos>=blen){ blen=fread(buf,1,sizeof(buf),stdin); bpos=0; if(blen==0) return -1; }
    while(bpos<blen && (buf[bpos]<'0'||buf[bpos]>'9') && buf[bpos]!='-'){ bpos++; if(bpos>=blen){ blen=fread(buf,1,sizeof(buf),stdin); bpos=0; if(blen==0) return -1; } }
    int sign=1;
    if(bpos<blen && buf[bpos]=='-'){ sign=-1; bpos++; }
    int x=0;
    while(bpos<blen && buf[bpos]>='0' && buf[bpos]<='9'){
        x=x*10+(buf[bpos]-'0'); bpos++;
        if(bpos>=blen){ blen=fread(buf,1,sizeof(buf),stdin); bpos=0; if(blen==0) break; }
    }
    return x*sign;
}
int main(){
    memset(head,-1,sizeof(head));
    int n=readInt(), m=readInt();
    if(n<0) return 0;
    for(int i=0;i<m;i++){
        int a=readInt(), b=readInt();
        if(a<0||b<0) break;
        addEdge(a,b,1);
        addEdge(b,a,-1);
    }
    long long g=0;          // 所有环长的 gcd
    long long spanSum=0;    // 无环情形：各连通块 span 之和
    for(int s=1;s<=n;s++){
        if(vis[s]) continue;
        int top=0; stk[top++]=s; vis[s]=1; d[s]=0;
        int mn=0, mx=0;
        while(top){
            int u=stk[--top];
            if(d[u]<mn) mn=d[u];
            if(d[u]>mx) mx=d[u];
            for(int e=head[u]; e!=-1; e=nxt[e]){
                int v=to[e];
                if(!vis[v]){
                    vis[v]=1; d[v]=d[u]+wt[e];
                    stk[top++]=v;
                } else {
                    long long diff=(long long)d[u]+wt[e]-d[v];
                    if(diff<0) diff=-diff;
                    g = (g==0)? diff : gcdInt((int)g,(int)diff);
                }
            }
        }
        spanSum += (long long)(mx-mn+1);
    }
    long long mxAns, mnAns;
    if(g>0){
        mxAns=g;
        mnAns=-1;
        for(long long an=3; an<=g; an++){
            if(g%an==0){ mnAns=an; break; }
        }
        if(mnAns<3) mnAns=-1;
        if(mxAns<3) { mxAns=-1; mnAns=-1; }
    } else {
        mxAns=spanSum;
        mnAns=3;
        if(mxAns<3){ mxAns=-1; mnAns=-1; }
    }
    printf("%lld %lld\n", mxAns, mnAns);
    return 0;
}
