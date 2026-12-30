#include <cstdio>
#include <cstring>
static int n;
static int w[905];
static int g[905*905];
static int ids[905];
static char dead[905];
static char inA[905];
static inline int readInt(){
    int c=getchar_unlocked();
    while(c<'0'||c>'9'){ if(c==EOF) return -1; c=getchar_unlocked(); }
    int r=0; while(c>='0'&&c<='9'){ r=r*10+(c-'0'); c=getchar_unlocked(); }
    return r;
}
int main(){
    n=readInt();
    if(n<=0) return 0;
    for(int i=0;i<n;i++){
        int* row=&g[i*n];
        for(int j=0;j<n;j++){ int v=readInt(); row[j]=(v>0); }
    }
    if(n==1){ printf("0\n"); return 0; }
    int cnt=n;
    for(int i=0;i<n;i++) ids[i]=i;
    int best=1<<30;
    for(int phase=0; phase<n-1; phase++){
        memset(w,0,sizeof(int)*0); // noop
        for(int k=0;k<cnt;k++){ w[ids[k]]=0; inA[ids[k]]=0; }
        int prev=-1, last=-1;
        for(int it=0; it<cnt; it++){
            int sel=-1, selw=-1;
            for(int k=0;k<cnt;k++){
                int u=ids[k];
                if(inA[u]) continue;
                if(w[u]>selw){ selw=w[u]; sel=u; }
            }
            if(it==cnt-1){ last=sel; break; }
            prev=sel; inA[sel]=1;
            int* row=&g[(size_t)sel*n];
            for(int k=0;k<cnt;k++){
                int u=ids[k];
                if(!inA[u] && row[u]) w[u]+=row[u];
            }
        }
        if(w[last]<best) best=w[last];
        if(best==1) break;
        if(prev>=0){
            int* rp=&g[(size_t)prev*n];
            int* rl=&g[(size_t)last*n];
            for(int k=0;k<cnt;k++){
                int u=ids[k];
                if(u==prev||u==last) continue;
                rp[u]+=rl[u];
                g[(size_t)u*n+prev]+=g[(size_t)u*n+last];
            }
        }
        // remove last from ids
        int pos=-1;
        for(int k=0;k<cnt;k++) if(ids[k]==last){ pos=k; break; }
        ids[pos]=ids[cnt-1]; cnt--;
    }
    printf("%d\n", 2*best);
    return 0;
}
