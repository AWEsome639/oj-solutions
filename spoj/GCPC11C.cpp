#include <cstdio>
#include <cstring>
static const int MAXN=10005;
static const int MAXH=100005;
static int head[MAXN], nxt[MAXH], to[MAXH], ecnt;
static int indeg[MAXN];
static int deg[MAXN];
static int que[MAXN];
static char buf[1<<16]; static int blen=0;
static inline void sweep(){ if(blen>0){ fwrite(buf,1,blen,stdout); blen=0; } }
static inline void putc_(char c){ buf[blen++]=c; if(blen>(1<<15)) sweep(); }
static inline void putint(int v){
    char t[12]; int k=0;
    if(v==0) t[k++]='0';
    while(v){ t[k++]=(char)('0'+v%10); v/=10; }
    while(k) putc_(t[--k]);
}
static char rbuf[1<<16]; static int rpos=0, rlen=0;
static inline int gc(){
    if(rpos>=rlen){ rlen=(int)fread(rbuf,1,sizeof(rbuf),stdin); rpos=0; if(rlen<=0) return -1; }
    return (unsigned char)rbuf[rpos++];
}
static inline int ri(){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9')) c=gc();
    if(c==-1) return -1;
    int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
    return x;
}
int main(){
    int C=ri();
    if(C<=0) return 0;
    for(int tc=0;tc<C;tc++){
        int n=ri(), h=ri();
        if(n<=0) break;
        for(int i=0;i<=n;i++){ head[i]=-1; indeg[i]=0; }
        ecnt=0;
        for(int i=0;i<h;i++){
            int a=ri(), b=ri();
            if(a<1||a>n||b<1||b>n||a==b) continue;
            to[ecnt]=b; nxt[ecnt]=head[a]; head[a]=ecnt; ecnt++;
            indeg[b]++;
        }
        int state=0; /* 0 ok, 1 missing, 2 recheck */
        int qh=0, qt=0, cnt=0;
        for(int i=1;i<=n;i++) deg[i]=indeg[i];
        for(int i=1;i<=n;i++) if(deg[i]==0) que[qt++]=i;
        while(qh<qt){
            int u=que[qh++]; cnt++;
            for(int e=head[u]; e!=-1; e=nxt[e]){
                int v=to[e];
                if(--deg[v]==0) que[qt++]=v;
            }
        }
        int outcnt=0;
        int seq[MAXN];
        if(cnt<n){
            state=2;
        } else {
            for(int i=1;i<=n;i++) deg[i]=indeg[i];
            qh=0; qt=0;
            for(int i=1;i<=n;i++) if(deg[i]==0) que[qt++]=i;
            while(qh<qt){
                if(qt-qh>1){ state=1; break; }
                int u=que[qh++];
                seq[outcnt++]=u;
                for(int e=head[u]; e!=-1; e=nxt[e]){
                    int v=to[e];
                    if(--deg[v]==0) que[qt++]=v;
                }
            }
        }
        if(state==0 && outcnt<n) state=2;
        if(state==0 && outcnt<n) state=2;
        if(state==0 && outcnt==n){
            for(int i=0;i<n;i++){ if(i) putc_(' '); putint(seq[i]); }
            putc_('\n');
        } else if(state==1){
            const char *m="missing hints\n";
            for(const char *p=m;*p;p++) putc_(*p);
        } else {
            const char *m="recheck hints\n";
            for(const char *p=m;*p;p++) putc_(*p);
        }
    }
    sweep();
    return 0;
}
