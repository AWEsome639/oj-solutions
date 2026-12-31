#include <cstdio>
#include <cstring>
static int dist[65536];
static int que[65536];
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
    int goal=0xFF00; /* vertices 9..16 on => bits 8..15 */
    for(int i=0;i<65536;i++) dist[i]=-1;
    int head=0, tail=0;
    dist[goal]=0; que[tail++]=goal;
    while(head<tail){
        int m=que[head++];
        int d=dist[m];
        if(d>=3) continue;
        for(int u=0;u<16;u++){
            int su=(m>>u)&1;
            for(int b=0;b<4;b++){
                int v=u^(1<<b);
                if(v>15) continue;
                if(((m>>v)&1)==su) continue;
                int nm = m ^ (1<<u) ^ (1<<v);
                if(dist[nm]<0){ dist[nm]=d+1; que[tail++]=nm; }
            }
        }
    }
    int T=ri();
    if(T<=0) return 0;
    for(int tc=1;tc<=T;tc++){
        int mask=0;
        for(int i=0;i<16;i++){
            int x=ri();
            if(x==1) mask |= (1<<i);
        }
        int d=dist[mask];
        if(d<0 || d>3) printf("Case #%d: more\n", tc);
        else printf("Case #%d: %d\n", tc, d);
    }
    return 0;
}
