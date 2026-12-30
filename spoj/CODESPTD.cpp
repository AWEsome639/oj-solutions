#include <cstdio>
#include <cstring>
#include <vector>
#define MOD 1000000007

static char g[55][8];
static int cur[1<<15], nxt[1<<15];
static int okSub[64];
static int valMask, allowUL, allowUR;

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,M;
        if(scanf("%d %d",&N,&M)!=2) break;
        for(int i=0;i<N;i++) scanf("%s", g[i]);
        int SZ = 1<<(3*M);
        int cm = (1<<M)-1;
        memset(cur,0,sizeof(int)*(size_t)SZ);
        cur[0]=1;
        for(int r=0;r<N;r++){
            valMask=0;
            for(int c=0;c<M;c++) if(g[r][c]=='.') valMask|=(1<<c);
            allowUL=0; allowUR=0;
            for(int c=1;c<M;c++) if(g[r][c-1]!='#') allowUL|=(1<<c);
            for(int c=0;c+1<M;c++) if(g[r][c+1]!='#') allowUR|=(1<<c);
            int blockedMask=0;
            for(int c=0;c<M;c++) if(g[r][c]=='#') blockedMask|=(1<<c);
            int freeMask = cm & ~blockedMask;
            int nok=0;
            for(int sub=0;sub<(1<<M);sub++){
                if(sub & ~valMask) continue;
                int good=1;
                int prev=-1;
                for(int c=0;c<M;c++){
                    if(!((sub>>c)&1)) continue;
                    if(prev>=0){
                        int blocked=0;
                        for(int k=prev+1;k<c;k++) if(g[r][k]=='#'){blocked=1;break;}
                        if(!blocked){good=0;break;}
                    }
                    prev=c;
                }
                if(good) okSub[nok++]=sub;
            }
            memset(nxt,0,sizeof(int)*(size_t)SZ);
            for(int s=0;s<SZ;s++){
                int v=cur[s];
                if(!v) continue;
                int V=s&cm, UL=(s>>M)&cm, UR=(s>>(2*M))&cm;
                int att=V|UL|UR;
                for(int i=0;i<nok;i++){
                    int sub=okSub[i];
                    if(sub & att) continue;
                    int nV=((V|sub)&freeMask);
                    int nUL=((( (UL|sub))<<1) & allowUL) & cm;
                    int nUR=((( (UR|sub))>>1) & allowUR);
                    int ns = nV | (nUL<<M) | (nUR<<(2*M));
                    int t2 = nxt[ns] + v;
                    if(t2>=MOD) t2-=MOD;
                    nxt[ns]=t2;
                }
            }
            memcpy(cur,nxt,sizeof(int)*(size_t)SZ);
        }
        long long ans=0;
        for(int s=0;s<SZ;s++) ans+=cur[s];
        ans=(ans-1)%MOD;
        if(ans<0) ans+=MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
